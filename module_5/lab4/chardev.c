
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/slab.h>

#define DEVICE_NAME "mychardev"
#define CLASS_NAME  "mychardev"
#define BUFFER_SIZE 256

struct my_device {
    dev_t dev_number;
    struct cdev cdev;
    struct class *device_class;
    struct device *device;

    char buffer[BUFFER_SIZE];
    size_t data_size;
    struct mutex lock;
};

static struct my_device *mydev;

/* Вызывается при открытии /dev/mychardev */
static int device_open(struct inode *inode, struct file *file)
{
    struct my_device *dev;

    dev = container_of(inode->i_cdev, struct my_device, cdev);
    file->private_data = dev;

    pr_info("mychardev: device opened\n");

    return 0;
}

/* Вызывается при закрытии /dev/mychardev */
static int device_release(struct inode *inode, struct file *file)
{
    pr_info("mychardev: device closed\n");

    return 0;
}

/* Передача данных из kernel space в user space */
static ssize_t device_read(struct file *file,
                           char __user *user_buffer,
                           size_t length,
                           loff_t *offset)
{
    struct my_device *dev = file->private_data;
    ssize_t result;

    if (mutex_lock_interruptible(&dev->lock))
        return -ERESTARTSYS;

    result = simple_read_from_buffer(
        user_buffer,
        length,
        offset,
        dev->buffer,
        dev->data_size
    );

    mutex_unlock(&dev->lock);

    if (result > 0)
        pr_info("mychardev: sent %zd bytes to userspace\n", result);

    return result;
}

/* Передача данных из user space в kernel space */
static ssize_t device_write(struct file *file,
                            const char __user *user_buffer,
                            size_t length,
                            loff_t *offset)
{
    struct my_device *dev = file->private_data;
    char temp[BUFFER_SIZE];
    size_t data_length;

    if (length == 0)
        return 0;

    if (length >= BUFFER_SIZE)
        return -EMSGSIZE;

    if (copy_from_user(temp, user_buffer, length))
        return -EFAULT;

    temp[length] = '\0';

    /* Необязательно хранить завершающий перевод строки от echo */
    data_length = length;
    if (data_length > 0 && temp[data_length - 1] == '\n') {
        temp[data_length - 1] = '\0';
        data_length--;
    }

    if (mutex_lock_interruptible(&dev->lock))
        return -ERESTARTSYS;

    memcpy(dev->buffer, temp, data_length + 1);
    dev->data_size = data_length;

    /* Следующее чтение начнётся с начала буфера */
    *offset = 0;

    mutex_unlock(&dev->lock);

    pr_info("mychardev: received %zu bytes from userspace\n",
            data_length);

    return length;
}

/* Таблица поддерживаемых файловых операций */
static const struct file_operations device_fops = {
    .owner   = THIS_MODULE,
    .open    = device_open,
    .release = device_release,
    .read    = device_read,
    .write   = device_write,
};

static int __init mychardev_init(void)
{
    int result;

    mydev = kzalloc(sizeof(*mydev), GFP_KERNEL);
    if (!mydev)
        return -ENOMEM;

    mutex_init(&mydev->lock);

    /* 1. Получаем динамический major и minor */
    result = alloc_chrdev_region(
        &mydev->dev_number,
        0,
        1,
        DEVICE_NAME
    );

    if (result < 0) {
        pr_err("mychardev: failed to allocate device number\n");
        goto error_free;
    }

    /* 2. Инициализируем и регистрируем cdev */
    cdev_init(&mydev->cdev, &device_fops);
    mydev->cdev.owner = THIS_MODULE;

    result = cdev_add(&mydev->cdev, mydev->dev_number, 1);
    if (result < 0) {
        pr_err("mychardev: failed to add cdev\n");
        goto error_unregister;
    }

    /* 3. Создаём класс устройства */
    mydev->device_class = class_create(THIS_MODULE, CLASS_NAME);
    if (IS_ERR(mydev->device_class)) {
        result = PTR_ERR(mydev->device_class);
        pr_err("mychardev: failed to create device class\n");
        goto error_cdev;
    }

    /* 4. Создаём /dev/mychardev */
    mydev->device = device_create(
        mydev->device_class,
        NULL,
        mydev->dev_number,
        NULL,
        DEVICE_NAME
    );

    if (IS_ERR(mydev->device)) {
        result = PTR_ERR(mydev->device);
        pr_err("mychardev: failed to create device\n");
        goto error_class;
    }

    pr_info("mychardev: module loaded\n");
    pr_info("mychardev: major=%d minor=%d\n",
            MAJOR(mydev->dev_number),
            MINOR(mydev->dev_number));

    return 0;

error_class:
    class_destroy(mydev->device_class);

error_cdev:
    cdev_del(&mydev->cdev);

error_unregister:
    unregister_chrdev_region(mydev->dev_number, 1);

error_free:
    kfree(mydev);
    mydev = NULL;

    return result;
}

static void __exit mychardev_exit(void)
{
    device_destroy(mydev->device_class, mydev->dev_number);
    class_destroy(mydev->device_class);
    cdev_del(&mydev->cdev);
    unregister_chrdev_region(mydev->dev_number, 1);

    kfree(mydev);

    pr_info("mychardev: module unloaded\n");
}

module_init(mychardev_init);
module_exit(mychardev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Character device driver with read and write support");
MODULE_VERSION("1.0");
