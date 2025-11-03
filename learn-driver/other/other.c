#include "linux/export.h"
#include "linux/moduleparam.h"
#include <linux/init.h>
#include <linux/module.h>

MODULE_LICENSE("GPL v2");

extern int myInt;
extern int myAdd(int a,int b);

int hello_init(void){
    printk("other module init..\n");
    printk("other module myInt : %d\n",myInt);
    printk("other module myAdd : %d\n",myAdd(20, 30));
    return 0;
}

void hello_exit(void){
    printk("other module exit...\n");
}

module_init(hello_init);
module_exit(hello_exit);

