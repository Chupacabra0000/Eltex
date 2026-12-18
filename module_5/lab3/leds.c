
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/tty.h>
#include <linux/kd.h>
#include <linux/vt.h>
#include <linux/vt_kern.h>
#include <linux/console_struct.h>
#include <linux/timer.h>
#include <linux/jiffies.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/errno.h>
#include <linux/mutex.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Shoaib");
MODULE_DESCRIPTION("Keyboard LED blinking controlled through sysfs");

#define BLINK_DELAY (HZ / 2)
#define LED_MASK    0x07
#define RESTORE_LEDS 0xFF

static struct timer_list led_timer;
static struct tty_driver *my_driver;
static struct tty_struct *my_tty;

static struct kobject *led_kobject;

static unsigned int led_mask;
static bool led_phase;

static DEFINE_MUTEX(led_mutex);

//Set keyboard LEDs using KDSETLED ioctl.
static void set_keyboard_leds(unsigned int value)
{
    if (!my_driver || !my_driver->ops ||
        !my_driver->ops->ioctl || !my_tty)
        return;

    my_driver->ops->ioctl(my_tty, KDSETLED, value);
}

//Timer callback: switches selected LEDs ON and OFF.
static void led_timer_callback(struct timer_list *timer)
{
    unsigned int mask = READ_ONCE(led_mask);

    if (!mask)
        return;

    led_phase = !led_phase;

    if (led_phase)
        set_keyboard_leds(mask);
    else
        set_keyboard_leds(0);

    mod_timer(&led_timer, jiffies + BLINK_DELAY);
}

/*
 * Read current mask:
 * cat /sys/kernel/kbleds/leds
 */
static ssize_t leds_show(struct kobject *kobj,
                         struct kobj_attribute *attr,
                         char *buf)
{
    return sysfs_emit(buf, "%u\n", READ_ONCE(led_mask));
}

/*
 * Write mask:
 * echo 7 > /sys/kernel/kbleds/leds
 */
static ssize_t leds_store(struct kobject *kobj,
                          struct kobj_attribute *attr,
                          const char *buf,
                          size_t count)
{
    unsigned int value;
    int ret;

    ret = kstrtouint(buf, 0, &value);

    if (ret)
        return ret;

    if (value > LED_MASK)
        return -EINVAL;

    mutex_lock(&led_mutex);

    //Stop previous timer before changing the mask.
    
    del_timer_sync(&led_timer);

    WRITE_ONCE(led_mask, value);
    led_phase = false;

    if (value == 0) {
        set_keyboard_leds(RESTORE_LEDS);
    } else {
        mod_timer(&led_timer, jiffies + 1);
    }

    mutex_unlock(&led_mutex);

    pr_info("kbleds: new LED mask = %u\n", value);

    return count;
}

// Create sysfs attribute.
static struct kobj_attribute leds_attribute =
    __ATTR(leds, 0664, leds_show, leds_store);

static int __init kbleds_init(void)
{
    int ret;

    pr_info("kbleds: loading module\n");

    //Get active virtual console.
    if (!vc_cons[fg_console].d) {
        pr_err("kbleds: active console not available\n");
        return -ENODEV;
    }

    my_tty = vc_cons[fg_console].d->port.tty;

    if (!my_tty) {
        pr_err("kbleds: TTY not available\n");
        return -ENODEV;
    }

    my_driver = my_tty->driver;

    //Initialize timer.
    timer_setup(&led_timer, led_timer_callback, 0);

    // Create /sys/kernel/kbleds/
    led_kobject = kobject_create_and_add("kbleds", kernel_kobj);

    if (!led_kobject)
        return -ENOMEM;

    //Create /sys/kernel/kbleds/leds
    ret = sysfs_create_file(led_kobject, &leds_attribute.attr);

    if (ret) {
        kobject_put(led_kobject);
        return ret;
    }

    pr_info("kbleds: sysfs initialized\n");

    return 0;
}

//Module cleanup.

static void __exit kbleds_exit(void)
{
    pr_info("kbleds: unloading module\n");

    //Remove sysfs interface.
    sysfs_remove_file(led_kobject, &leds_attribute.attr);
    kobject_put(led_kobject);

    //Stop timer.
    del_timer_sync(&led_timer);

    //Restore normal keyboard LED operation.
    WRITE_ONCE(led_mask, 0);
    set_keyboard_leds(RESTORE_LEDS);

    pr_info("kbleds: unloaded\n");
}

module_init(kbleds_init);
module_exit(kbleds_exit);
