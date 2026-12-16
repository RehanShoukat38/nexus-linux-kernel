#include <linux/module.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/mutex.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include "group_ioctl.h"
static char buf[2048];static unsigned int len;static DEFINE_MUTEX(lock);static DECLARE_WAIT_QUEUE_HEAD(queue);static unsigned long opens,bytes_read,bytes_written;static struct proc_dir_entry *entry;
static int op(struct inode*i,struct file*f){mutex_lock(&lock);opens++;mutex_unlock(&lock);return nonseekable_open(i,f);}
static int rel(struct inode*i,struct file*f){return 0;}
static ssize_t rd(struct file*f,char __user*b,size_t n,loff_t*o){int ret;if(!n)return 0;for(;;){if(mutex_lock_interruptible(&lock))return -ERESTARTSYS;if(len)break;mutex_unlock(&lock);if(f->f_flags&O_NONBLOCK)return -EAGAIN;ret=wait_event_interruptible(queue,READ_ONCE(len)>0);if(ret)return ret;}n=min_t(size_t,n,len);if(copy_to_user(b,buf,n)){mutex_unlock(&lock);return -EFAULT;}memmove(buf,buf+n,len-n);len-=n;bytes_read+=n;mutex_unlock(&lock);return n;}
static ssize_t wr(struct file*f,const char __user*b,size_t n,loff_t*o){char tmp[2048];if(!n)return 0;if(n>sizeof(tmp))return -EMSGSIZE;if(copy_from_user(tmp,b,n))return -EFAULT;if(mutex_lock_interruptible(&lock))return -ERESTARTSYS;if(n>sizeof(buf)-len){mutex_unlock(&lock);return -ENOSPC;}memcpy(buf+len,tmp,n);len+=n;bytes_written+=n;mutex_unlock(&lock);wake_up_interruptible(&queue);return n;}
static long ctl(struct file*f,unsigned int cmd,unsigned long arg){unsigned int count;mutex_lock(&lock);switch(cmd){case GROUP_CLEAR:len=0;mutex_unlock(&lock);return 0;case GROUP_COUNT:count=len;mutex_unlock(&lock);return copy_to_user((void __user*)arg,&count,sizeof count)?-EFAULT:0;default:mutex_unlock(&lock);return -ENOTTY;}}
static const struct file_operations ops={.owner=THIS_MODULE,.open=op,.release=rel,.read=rd,.write=wr,.unlocked_ioctl=ctl};
static struct miscdevice dev={.minor=MISC_DYNAMIC_MINOR,.name="group5",.fops=&ops,.mode=0600};
static int stats(struct seq_file*s,void*v){mutex_lock(&lock);seq_printf(s,"Opens: %lu\nBytes read: %lu\nBytes written: %lu\nBuffer used: %u / 2048\n",opens,bytes_read,bytes_written,len);mutex_unlock(&lock);return 0;}
static int sop(struct inode*i,struct file*f){return single_open(f,stats,NULL);}
static const struct proc_ops pops={.proc_open=sop,.proc_read=seq_read,.proc_lseek=seq_lseek,.proc_release=single_release};
static int __init start(void){int ret=misc_register(&dev);if(ret)return ret;entry=proc_create("group5_stats",0444,NULL,&pops);if(!entry){misc_deregister(&dev);return -ENOMEM;}return 0;}
static void __exit stop(void){proc_remove(entry);misc_deregister(&dev);}module_init(start);module_exit(stop);MODULE_LICENSE("GPL");
