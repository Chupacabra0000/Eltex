// chardev.c - символьное устройство: обмен строками между userspace и ядром
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/atomic.h>
#include <linux/version.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Shoaib");
MODULE_DESCRIPTION("Simple char device: kernel <-> userspace exchange");

#define DEVICE_NAME "chardev"
#define BUF_LEN     256

static int major;
static struct class *cls;

static char msg[BUF_LEN] = "Hello from kernel!\n";
static size_t msg_len = 19;          /* длина строки "Hello from kernel!\n" */
static DEFINE_MUTEX(msg_lock);       /* защищает msg и msg_len */

static atomic_t open_count = ATOMIC_INIT(0);
static atomic_t write_count = ATOMIC_INIT(0);

static int device_open(struct inode *inode, struct file *file)
{
	atomic_inc(&open_count);
	pr_info("%s: open #%d\n", DEVICE_NAME, atomic_read(&open_count));
	return 0;
}

static int device_release(struct inode *inode, struct file *file)
{
	pr_info("%s: closed\n", DEVICE_NAME);
	return 0;
}

/* Ядро -> userspace */
static ssize_t device_read(struct file *filp, char __user *buf,
			   size_t count, loff_t *ppos)
{
	ssize_t ret;

	if (mutex_lock_interruptible(&msg_lock))
		return -ERESTARTSYS;

	/* сама учитывает смещение *ppos, использует copy_to_user и
	 * возвращает 0 (EOF), когда данные закончились */
	ret = simple_read_from_buffer(buf, count, ppos, msg, msg_len);

	mutex_unlock(&msg_lock);
	return ret;
}

/* userspace -> ядро */
static ssize_t device_write(struct file *filp, const char __user *buf,
			    size_t count, loff_t *ppos)
{
	if (count == 0)
		return 0;
	if (count >= BUF_LEN)            /* оставляем место под '\0' */
		return -ENOSPC;

	if (mutex_lock_interruptible(&msg_lock))
		return -ERESTARTSYS;

	if (copy_from_user(msg, buf, count)) {
		mutex_unlock(&msg_lock);
		return -EFAULT;
	}
	msg[count] = '\0';
	msg_len = count;

	mutex_unlock(&msg_lock);

	atomic_inc(&write_count);
	pr_info("%s: got %zu bytes from user (write #%d)\n",
		DEVICE_NAME, count, atomic_read(&write_count));
	return count;
}

static const struct file_operations chardev_fops = {
	.owner   = THIS_MODULE,   /* ядро само следит за счётчиком ссылок модуля */
	.open    = device_open,
	.release = device_release,
	.read    = device_read,
	.write   = device_write,
};

static int __init chardev_init(void)
{
	struct device *dev;

	major = register_chrdev(0, DEVICE_NAME, &chardev_fops);
	if (major < 0) {
		pr_alert("%s: register_chrdev failed: %d\n", DEVICE_NAME, major);
		return major;
	}

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 4, 0)
	cls = class_create(DEVICE_NAME);
#else
	cls = class_create(THIS_MODULE, DEVICE_NAME);
#endif
	if (IS_ERR(cls)) {
		unregister_chrdev(major, DEVICE_NAME);
		return PTR_ERR(cls);
	}

	dev = device_create(cls, NULL, MKDEV(major, 0), NULL, DEVICE_NAME);
	if (IS_ERR(dev)) {
		class_destroy(cls);
		unregister_chrdev(major, DEVICE_NAME);
		return PTR_ERR(dev);
	}

	pr_info("%s: major=%d, device /dev/%s created\n",
		DEVICE_NAME, major, DEVICE_NAME);
	return 0;
}

static void __exit chardev_exit(void)
{
	device_destroy(cls, MKDEV(major, 0));
	class_destroy(cls);
	unregister_chrdev(major, DEVICE_NAME);
	pr_info("%s: unloaded\n", DEVICE_NAME);
}

module_init(chardev_init);
module_exit(chardev_exit);
