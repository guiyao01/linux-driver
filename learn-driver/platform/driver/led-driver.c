#include "asm-generic/errno-base.h"
#include "linux/export.h"
#include "linux/ioport.h"
#include "linux/platform_device.h"
#include <linux/init.h>
#include <linux/module.h>

MODULE_LICENSE("GPL v2");

static int smartcar_led_probe(struct platform_device *pdev){
    struct resource *muxio_res;
    struct resource *gpio_res;

    printk("smartcar led probe :%s\n",pdev->name);

    muxio_res = platform_get_resource(pdev,IORESOURCE_MEM,0);
    if(!muxio_res){
        printk("Fail to platform_get_resource MUXIO_RES\n");
        return -ENODEV;
    }
    printk("muxio reg addr:%#x\n",(unsigned int)muxio_res->start);

    gpio_res = platform_get_resource(pdev,IORESOURCE_MEM,1);
    if(!gpio_res){
        printk("Fail to platform_get_resource GPIO_RES\n");
        return -ENODEV;
    }
    printk("gpio reg addr:%#x\n",(unsigned int)gpio_res->start);

    return 0;
}

static int smartcar_led_remove(struct platform_device *pdev){
    printk("smartcar led remove :%s\n",pdev->name);
    return 0;
}


struct platform_driver smartcar_led_driver = {
    .driver     = {
        .name   = "smartvehicle-led",
        .owner  = THIS_MODULE,
    },
    .probe      = smartcar_led_probe,
    .remove     = smartcar_led_remove,
};

static int led_driver_init(void){
    int err;
    err = platform_driver_register(&smartcar_led_driver);
    if(err){
        printk("Fail to platform_driver_register\n");
        return err;
    }
    return 0;
}

static void led_driver_exit(void){
    platform_driver_unregister(&smartcar_led_driver);
    return;
}

module_init(led_driver_init);
module_exit(led_driver_exit);