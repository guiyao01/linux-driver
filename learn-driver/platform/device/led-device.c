#include "linux/ioport.h"
#include "linux/kernel.h"
#include "linux/platform_device.h"
#include <linux/init.h>
#include <linux/module.h>

#define LED_MUXIO_REGPHY_ADDR 0x20E00B0
#define LED_MUXIO_REG_SIZE    0x4
#define LED_GPIO_BASE_ADDR    0x209C000
#define LED_GPIO_ADDR_SIZE    0x8

MODULE_LICENSE("GPL v2");

void smartcar_led_release(struct device *dev){
    
}

struct resource smartcat_led_resources[] = {
    [0] = {
        .start = LED_MUXIO_REGPHY_ADDR,
        .end   = LED_MUXIO_REGPHY_ADDR + LED_MUXIO_REG_SIZE -1,
        .flags = IORESOURCE_MEM,
    },
    [1] = {
        .start = LED_GPIO_BASE_ADDR,
        .end   = LED_GPIO_BASE_ADDR + LED_GPIO_ADDR_SIZE - 1,
        .flags = IORESOURCE_MEM,
    },
};

struct platform_device smartcar_led = {
    .name          = "smartvehicle-led",
    .resource      = smartcat_led_resources,
    .num_resources = ARRAY_SIZE(smartcat_led_resources),
    .dev  = {
        .release = smartcar_led_release,
    },
};

static int led_device_init(void){
    int err;
    err = platform_device_register(&smartcar_led);
    if(err){
        printk("Fail to platform_device_register\n");
        return err;
    }
    return 0;
}

static void led_device_exit(void){
    platform_device_unregister(&smartcar_led);
    return;
}

module_init(led_device_init);
module_exit(led_device_exit);

