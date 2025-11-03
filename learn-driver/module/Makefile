ifeq ($(KERNELRELEASE),)

X86_KERNEL_BUILD=/lib/modules/$(shell uname -r)/build
ARM_KERNEL_BUILD=/home/gy/imx6ull-iot-smart-car/kernel/linux-imx-rel_....
MODULE_PATH=$(shell pwd)

x86_module:
	make -C $(X86_KERNEL_BUILD) M=$(MODULE_PATH) modules
arm_module:
	make -C $(ARM_KERNEL_BUILD) M=$(MODULE_PATH) modules ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf-
	cp hello.ko /home/linux/imx...../fs/rootfs
clean:
	make -C $(X86_KERNEL_BUILD) M=$(MODULE_PATH) clean

else
	obj-m = hello.o
endif
