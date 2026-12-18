#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

// Module information 
MODULE_DESCRIPTION("My first custom Linux Hello World kernel module");
MODULE_AUTHOR("Shoaib");
MODULE_LICENSE("Shoaib Custom License"); // valid but taints kernel
//MODULE_LICENSE("GPL"); //without a valid License buld fails in kernels  version 4 and above though optional in versions like 2.6 and below


// Function called when the module is loaded 
static int __init hello_init(void)
{
    printk(KERN_INFO "HelloModule: Hello, Linux Kernel!\n");
    return 0;
}

// Function called when the module is unloaded 
static void __exit hello_exit(void)
{
    printk(KERN_INFO "HelloModule: Goodbye, Linux Kernel!\n");
}

// Register initialization and cleanup functions
module_init(hello_init);
module_exit(hello_exit);

