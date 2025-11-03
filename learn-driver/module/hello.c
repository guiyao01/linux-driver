#include "linux/export.h"
#include "linux/moduleparam.h"
#include <linux/init.h>
#include <linux/module.h>

MODULE_LICENSE("GPL v2");

int myInt = 100;
module_param(myInt,int,0644);
MODULE_PARM_DESC(myInt,"module param myInt");

char myString[100] = "this is myString";
module_param_string(myStringParam, myString,sizeof(myString), 0644);

int len = 3;
int myArray[10] = {2,22,222};
module_param_array(myArray, int, &len, 0644);

int myAdd(int a,int b){
    printk("hello module myAdd invoke\n");
    return a + b;
}
EXPORT_SYMBOL(myInt);
EXPORT_SYMBOL(myAdd);

int hello_init(void){
    int i;
    printk("hello module init..\n");
    printk("hello module myInt: %d\n",myInt);
    printk("hello module myString : %s\n",myString);

    printk("hello module myArray:");
    for(i = 0;i<len;i++){
        printk("%d ",myArray[i]);
    }
    printk("\n");
    return 0;
}

void hello_exit(void){
    printk("hello module exit...\n");
}

module_init(hello_init);
module_exit(hello_exit);

