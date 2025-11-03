#include "linux/cdev.h"
#include "linux/err.h"
#include "linux/export.h"
#include "linux/fs.h"
#include "linux/gfp.h"
#include "linux/kdev_t.h"
#include "linux/slab.h"
#include "linux/types.h"
#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>


#define LED_DEVICE_MAJOR 240
#define LED_DEVICE_MINOR 0

#define LED_DEVICE_ON  _IO('L',0x01)
#define LED_DEVICE_OFF _IO('l',0x02)

MODULE_LICENSE("GPL v2");

struct led_device{
    dev_t devid;
    struct device *dev;
    struct class *class;
    struct cdev led_cdev;
};

//character deivce create and mem allocate
struct led_device *pled;

static int led_device_open(struct inode *inode,struct file *file){
    printk("led device open\n");
    return 0;
}

static int led_device_release(struct inode *inode,struct file *file){
    printk("led device release\n");
    return 0;
}

static long led_device_ioctl(struct file *file,unsigned int cmd,unsigned long arg){
    switch(cmd){
        case LED_DEVICE_ON:
            printk("led device on\n");
            break;
        case LED_DEVICE_OFF:
            printk("led device off\n");
            break;
    }
    return 0;
}

static const struct file_operations led_device_ops = {
    .owner   = THIS_MODULE,
    .open    = led_device_open,
    .release = led_device_release,
    .unlocked_ioctl = led_device_ioctl,
};

int led_driver_init(void){
    int err;

    pled = kmalloc(sizeof(*pled),GFP_KERNEL);
    if(!pled){
        printk("Fail to kmalloc\n");
        err = -ENOMEM;
        goto err_kmalloc;
    }
    // record in operation func
    cdev_init(&pled->led_cdev,&led_device_ops);

    //register device num
#if 0    
    pled->devid = MKDEV(LED_DEVICE_MAJOR,LED_DEVICE_MINOR);
    err = register_chrdev_region(pled->devid,1,"led-device");
    if(err){
        printk("Fail to register_chrdev_region\n");
        kfree(pled);
        return err;
    }
#endif
    err = alloc_chrdev_region(&pled->devid,0,1,"led-device");
    if(err){
        printk("Fail to alloc_chrdev_region\n");
        goto err_alloc_chrdev_region;
    }
    printk("led device MAJOR:%d MINOR:%d\n",MAJOR(pled->devid),MINOR(pled->devid));
    
    //add device base on device num
    err = cdev_add(&pled->led_cdev, pled->devid,1);
    if(err){
        printk("Fail to cdev_add\n");
        goto err_cdev_add;        
    }
    //create class
    pled->class = class_create(THIS_MODULE,"imx6ull-leds");
    if(IS_ERR(pled->class)){
        err = PTR_ERR(pled->class);
        printk("Fail to class_create\n");
        goto err_class_create;
    }
    //create  device and export device number info
    pled->dev = device_create(pled->class,NULL,pled->devid,NULL,"led-device");
    if(IS_ERR(pled->dev)){
        err = PTR_ERR(pled->dev);
        printk("Fail to device_create\n");
        goto err_device_create;
    }

    return 0;
    
err_device_create:
    class_destroy(pled->class);
err_class_create:
    cdev_del(&pled->led_cdev);
err_cdev_add:
    unregister_chrdev_region(pled->devid, 1);
err_alloc_chrdev_region:
    kfree(pled);
err_kmalloc:
    return err;
}

void led_driver_exit(void){
    device_destroy(pled->class,pled->devid);
    class_destroy(pled->class);
    cdev_del(&pled->led_cdev);
    unregister_chrdev_region(pled->devid, 1);
    kfree(pled);
    return;
}

module_init(led_driver_init);
module_exit(led_driver_exit);
