#define _GNU_SOURCE
#include <sched.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static double now(clockid_t c){struct timespec t;clock_gettime(c,&t);return t.tv_sec+t.tv_nsec/1e9;}
int main(int argc,char**argv){int rt=argc>1;cpu_set_t allowed,one;CPU_ZERO(&allowed);if(sched_getaffinity(0,sizeof allowed,&allowed))return 1;int cpu=0;while(cpu<CPU_SETSIZE&&!CPU_ISSET(cpu,&allowed))cpu++;if(cpu==CPU_SETSIZE)return 1;CPU_ZERO(&one);CPU_SET(cpu,&one);double end=now(CLOCK_MONOTONIC)+4;for(int i=0;i<3;i++){pid_t p=fork();if(p<0){perror("fork");return 1;}if(!p){if(sched_setaffinity(0,sizeof one,&one)){perror("affinity");_exit(1);}if(rt){struct sched_param sp={.sched_priority=1+(i==2)};if(sched_setscheduler(0,SCHED_RR,&sp)){perror("SCHED_RR");_exit(1);}}else if(setpriority(PRIO_PROCESS,0,i*5)){perror("nice");_exit(1);}double begin=now(CLOCK_PROCESS_CPUTIME_ID);volatile unsigned long x=0;while(now(CLOCK_MONOTONIC)<end){for(int j=0;j<10000;j++)x++;}double used=now(CLOCK_PROCESS_CPUTIME_ID)-begin;printf("PID %d %s=%d CPU seconds %.3f share of 4s %.1f%%\n",getpid(),rt?"RR priority":"nice",rt?1+(i==2):i*5,used,used*25);fflush(stdout);_exit(0);}}int st,fail=0;while(wait(&st)>0)if(!WIFEXITED(st)||WEXITSTATUS(st))fail=1;return fail;}
