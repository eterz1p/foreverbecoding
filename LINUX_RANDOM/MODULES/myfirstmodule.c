#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("GPL");

static int __init my_init(void)
{

    printk(KERN_INFO "Hello world 1.\n");
	// A non 0 return means init_module failed; module can't be loaded. 
    return 1;
}

static void __exit my_exit(void)
{
    printk(KERN_INFO "Goodbye world 1.\n");
}

module_init(my_init);
module_exit(my_exit);
