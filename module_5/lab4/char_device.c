
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Shoaib");
MODULE_DESCRIPTION("Character device driver with read and write support");
MODULE_VERSION("1.0");

#define DEVICE_NAME "simple_char"
#define CLASS_NAME  "simple_char_class"
#define BUFFER_SIZE 256

/* Device information */
static dev_t device_number;
static struct cdev simple_cdev;
static struct class *simple_class;
static struct device *simple_device;

/* Kernel buffer */
static char device_buffer[BUFFER_SIZE] = "Hello from kernel!\n";
static size_t data_size = sizeof("Hello from kernel!\n") - 1;

/* Protect shared buffer */
static DEFINE_MUTEX(buffer_mutex);


/* Called when userspace opens /dev/simple_char */
static int device_open(struct inode *inode, struct file *file)
{
    pr_info("simple_char: device opened\n");

    return 0;
}


/* Called when userspace closes the device */
static int device_release(struct inode *inode, struct file *file)
{
    pr_info("simple_char: device closed\n");

    return 0;
}


/* Send data from kernel to userspace */
static ssize_t device_read(
    struct file *file,
    char __user *user_buffer,
    size_t count,
    loff_t *offset)
{
    size_t bytes_to_read;

    if (mutex_lock_interruptible(&buffer_mutex))
        return -ERESTARTSYS;

    /* EOF: no more data available */
    if (*offset >= data_size) {
        mutex_unlock(&buffer_mutex);
        return 0;
    }

    /* Calculate remaining data */
    bytes_to_read = min(count, data_size - (size_t)*offset);

    /* Copy data into userspace */
    if (copy_to_user(
            user_buffer,
            device_buffer + *offset,
            bytes_to_read)) {

        mutex_unlock(&buffer_mutex);
        return -EFAULT;
    }

    *offset += bytes_to_read;

    mutex_unlock(&buffer_mutex);

    pr_info("simple_char: read %zu bytes\n", bytes_to_read);

    return bytes_to_read;
}


/* Receive data from userspace */
static ssize_t device_write(
    struct file *file,
    const char __user *user_buffer,
    size_t count,
    loff_t *offset)
{
    char temporary_buffer[BUFFER_SIZE];
    size_t bytes_to_write;

    if (count == 0)
        return 0;

    /* Limit the data to buffer capacity */
    bytes_to_write = min(count, (size_t)(BUFFER_SIZE - 1));

    /* Copy userspace data into a temporary kernel buffer */
    if (copy_from_user(
            temporary_buffer,
            user_buffer,
            bytes_to_write)) {

        return -EFAULT;
    }

    temporary_buffer[bytes_to_write] = '\0';

    if (mutex_lock_interruptible(&buffer_mutex))
        return -ERESTARTSYS;

    /* Replace the previous kernel buffer contents */
    memcpy(device_buffer, temporary_buffer, bytes_to_write);

    device_buffer[bytes_to_write] = '\0';
    data_size = bytes_to_write;

    /* Next read starts from the beginning */
    *offset = 0;

    mutex_unlock(&buffer_mutex);

    pr_info("simple_char: written %zu bytes\n", bytes_to_write);

    return bytes_to_write;
}


/* Connect system calls to driver functions */
static const struct file_operations device_fops = {
    .owner   = THIS_MODULE,
    .open    = device_open,
    .release = device_release,
    .read    = device_read,
    .write   = device_write,
};


/* Module initialization */
static int __init simple_char_init(void)
{
    int result;

    pr_info("simple_char: initializing module\n");

    /* 1. Allocate device number dynamically */
    result = alloc_chrdev_region(
        &device_number,
        0,
        1,
        DEVICE_NAME
    );

    if (result < 0) {
        pr_err("simple_char: failed to allocate device number\n");
        return result;
    }

    pr_info(
        "simple_char: major=%d minor=%d\n",
        MAJOR(device_number),
        MINOR(device_number)
    );

    /* 2. Initialize character device */
    cdev_init(&simple_cdev, &device_fops);

    simple_cdev.owner = THIS_MODULE;

    /* 3. Register character device */
    result = cdev_add(&simple_cdev, device_number, 1);

    if (result < 0) {
        pr_err("simple_char: cdev_add failed\n");
        goto error_unregister;
    }

    /* 4. Create device class */
    simple_class = class_create(CLASS_NAME);

    if (IS_ERR(simple_class)) {
        result = PTR_ERR(simple_class);
        pr_err("simple_char: class creation failed\n");
        goto error_cdev;
    }

    /* 5. Create /dev/simple_char */
    simple_device = device_create(
        simple_class,
        NULL,
        device_number,
        NULL,
        DEVICE_NAME
    );

    if (IS_ERR(simple_device)) {
        result = PTR_ERR(simple_device);
        pr_err("simple_char: device creation failed\n");
        goto error_class;
    }

    pr_info("simple_char: module loaded successfully\n");

    return 0;


error_class:
    class_destroy(simple_class);

error_cdev:
    cdev_del(&simple_cdev);

error_unregister:
    unregister_chrdev_region(device_number, 1);

    return result;
}


/* Module cleanup */
static void __exit simple_char_exit(void)
{
    device_destroy(simple_class, device_number);

    class_destroy(simple_class);

    cdev_del(&simple_cdev);

    unregister_chrdev_region(device_number, 1);

    pr_info("simple_char: module unloaded\n");
}


module_init(simple_char_init);
module_exit(simple_char_exit);