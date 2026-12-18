
obj-m += char_device.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

CC := gcc
CFLAGS := -Wall -Wextra -std=c11 -O2

all: module user_app

module:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

user_app: user_app.c
	$(CC) $(CFLAGS) user_app.c -o user_app

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f user_app

.PHONY: all module clean
