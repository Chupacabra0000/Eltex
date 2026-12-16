#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>



MODULE_AUTHOR("Shoaib Shahid")
MODULE_DESCRIPTION("This is a simple laodable kernel module which can be loaded into the running kernel without rebuilding the entire kernel.")
MODULE_LICENCSE("My License")

static int init_module(void){
    printk(KERN_INFO "THIS IS MY FIRST KERNEL LOADABLE MODULE");
    return 0;
}

static void cleanup_module(void){
    printk(KERN_INFO "Good bye from module");
}

module_init(init_module);
module_exit(cleanup_module);