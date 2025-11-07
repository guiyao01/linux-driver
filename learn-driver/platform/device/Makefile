ifeq ($(KERNELRELEASE),)
X86_KERNEL_BUILD=/lib/modules/$(shell uname -r)/build
MODULE_PATH=$(shell pwd)

x86_module:
	make -C $(X86_KERNEL_BUILD) M=$(MODULE_PATH) modules

clean:
	make -C $(X86_KERNEL_BUILD) M=$(MODULE_PATH) clean

else
	obj-m = led-device.o
endif