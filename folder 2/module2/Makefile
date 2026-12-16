obj-m := schedinfo.o
KDIR ?= /lib/modules/$(shell uname -r)/build
.PHONY: all clean
all:
	$(MAKE) -C "$(KDIR)" M="$(CURDIR)" modules
	$(CC) -O2 -Wall -Wextra schedtest.c -o schedtest
clean:
	$(MAKE) -C "$(KDIR)" M="$(CURDIR)" clean
	rm -f schedtest
