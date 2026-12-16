obj-m := memstat.o
KDIR ?= /lib/modules/$(shell uname -r)/build
.PHONY: all clean
all:
	$(MAKE) -C "$(KDIR)" M="$(CURDIR)" modules
	$(CC) -O2 -Wall -Wextra memtest.c -o memtest
clean:
	$(MAKE) -C "$(KDIR)" M="$(CURDIR)" clean
	rm -f memtest
