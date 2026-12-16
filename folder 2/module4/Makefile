obj-m := group_dev.o
KDIR ?= /lib/modules/$(shell uname -r)/build
.PHONY: all clean
all:
	$(MAKE) -C "$(KDIR)" M="$(CURDIR)" modules
	$(CC) -O2 -Wall -Wextra devtest.c -o devtest
clean:
	$(MAKE) -C "$(KDIR)" M="$(CURDIR)" clean
	rm -f devtest
