
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/version.h>
#include <linux/string.h>

/* Module configuration */
#define PROC_FILENAME "hello_info"
#define PROC_FILE_MODE 0644
#define MESSAGE_SIZE 256

/* Module variables */
static struct proc_dir_entry *proc_entry;

static char message[MESSAGE_SIZE] = "Hello from Kernel!\n";
static size_t message_length = sizeof("Hello from Kernel!\n") - 1;

static DEFINE_MUTEX(message_mutex);

/* Read data from kernel space */
static ssize_t proc_read(
    struct file *file,
    char __user *user_buffer,
    size_t count,
    loff_t *position)
{
    ssize_t result;

    mutex_lock(&message_mutex);

    result = simple_read_from_buffer(
        user_buffer,
        count,
        position,
        message,
        message_length
    );

    mutex_unlock(&message_mutex);

    return result;
}

/* Write data from user space */
static ssize_t proc_write(
    struct file *file,
    const char __user *user_buffer,
    size_t count,
    loff_t *position)
{
    char input[MESSAGE_SIZE];

    if (count == 0)
        return 0;

    if (count >= sizeof(input))
        return -E2BIG;

    if (copy_from_user(input, user_buffer, count))
        return -EFAULT;

    input[count] = '\0';

    mutex_lock(&message_mutex);

    memcpy(message, input, count);
    message[count] = '\0';
    message_length = count;

    mutex_unlock(&message_mutex);

    pr_info("proc_module: received %zu bytes\n", count);

    return count;
}

/* Kernel version compatibility */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 6, 0)

static const struct proc_ops proc_file_ops = {
    .proc_read = proc_read,
    .proc_write = proc_write,
};

#else

static const struct file_operations proc_file_ops = {
    .owner = THIS_MODULE,
    .read = proc_read,
    .write = proc_write,
};

#endif

/* Module initialization */
static int __init proc_module_init(void)
{
    proc_entry = proc_create(
        PROC_FILENAME,
        PROC_FILE_MODE,
        NULL,
        &proc_file_ops
    );

    if (!proc_entry) {
        pr_err("proc_module: failed to create /proc/%s\n",
               PROC_FILENAME);
        return -ENOMEM;
    }

    pr_info("proc_module: /proc/%s created\n", PROC_FILENAME);

    return 0;
}

/* Module cleanup */
static void __exit proc_module_exit(void)
{
    proc_remove(proc_entry);

    pr_info("proc_module: /proc/%s removed\n", PROC_FILENAME);
}

module_init(proc_module_init);
module_exit(proc_module_exit);

MODULE_DESCRIPTION("Kernel and User Space communication through procfs");
MODULE_AUTHOR("Your Name");
MODULE_LICENSE("GPL");
