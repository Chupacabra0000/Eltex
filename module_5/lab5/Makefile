obj-m += netlink_module.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules
	gcc -Wall -Wextra -std=c11 -O2 user_app.c -o user_app

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f user_app