#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(void){unsigned char *p=malloc(96*1024*1024);if(!p)return 1;printf("PID: %d\n",getpid());for(int m=16;m<=96;m+=16){for(size_t i=(m-16)*1024UL*1024;i<m*1024UL*1024;i+=4096)((volatile unsigned char*)p)[i]=1;printf("Touched %d MB\n",m);fflush(stdout);FILE*f=fopen("/proc/memstat_g5","w");if(f){fprintf(f,"%d\n",getpid());fclose(f);system("cat /proc/memstat_g5 | head -12");}sleep(2);}free(p);return 0;}
