#ifndef GROUP_IOCTL_H
#define GROUP_IOCTL_H
#include <linux/ioctl.h>
#define GROUP_CLEAR _IO('G',1)
#define GROUP_COUNT _IOR('G',2,unsigned int)
#endif
