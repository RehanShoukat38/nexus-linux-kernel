#define _GNU_SOURCE
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include "syscall_numbers.h"
struct zen_process { int pid,tgid,nice; char comm[16]; };
struct zen_group { unsigned int group,rr_ms,threshold_mb,buffer_bytes; };
int main(void){
 struct zen_process p; struct zen_group g;
 if(syscall(ZEN_PROCESS,&p)||syscall(ZEN_GROUP,&g)){perror("syscall (boot custom kernel first)");return 1;}
 printf("PID=%d TGID=%d nice=%d name=%s\n",p.pid,p.tgid,p.nice,p.comm);
 printf("Group=%u RR=%u ms threshold=%u MB buffer=%u bytes\n",g.group,g.rr_ms,g.threshold_mb,g.buffer_bytes);
 errno=0; long ret=syscall(ZEN_PROCESS,NULL); printf("NULL: ret=%ld errno=%d (%s)\n",ret,errno,strerror(errno));
 return p.pid!=getpid() || g.group!=5;
}
