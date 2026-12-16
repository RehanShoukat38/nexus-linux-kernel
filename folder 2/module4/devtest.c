#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <string.h>
#include "group_ioctl.h"
int main(void){int fd=open("/dev/group5",O_RDWR|O_NONBLOCK);if(fd<0){perror("open");return 1;}if(ioctl(fd,GROUP_CLEAR)){perror("clear");return 1;}for(int i=0;i<2;i++){pid_t p=fork();if(p<0)return 1;if(!p){char msg[64];int n=snprintf(msg,sizeof msg,"Writer %d PID %d\n",i,getpid());if(write(fd,msg,n)!=n){perror("write");_exit(1);}_exit(0);}}int st,fail=0;while(wait(&st)>0)if(!WIFEXITED(st)||WEXITSTATUS(st))fail=1;unsigned int n;if(ioctl(fd,GROUP_COUNT,&n)){perror("count");return 1;}printf("Buffered bytes: %u\n",n);char b[2048];ssize_t k=read(fd,b,sizeof b);if(k<0){perror("read");return 1;}fwrite(b,1,k,stdout);close(fd);return fail;}
