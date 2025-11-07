#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define LED_DEVICE_ON  _IO('L',0x01)
#define LED_DEVICE_OFF _IO('L',0x02)

int main(){
	int fd,ret;
	
	fd = open("/dev/led-device",O_RDWR);
	if(fd < 0){
		perror("Fail to open");
		return -1;
	}

	printf("open /dev/led-device success. fd:%d\n",fd);
	
	while(1){
		ret = ioctl(fd,LED_DEVICE_ON);
		if(ret < 0){
			perror("Fail to led_device_ioctl LED_DEVICE_ON");
			return -1;
		}
		sleep(1);
		ret = ioctl(fd,LED_DEVICE_OFF);
		if(ret < 0){
			perror("Fail to led_device_ioctl LED_DEVICE_OFF");
			return -1;
		}
		sleep(1);
	}

	close(fd);


	return 0;
}
