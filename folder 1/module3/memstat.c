#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/mm.h>
#include <linux/sched/signal.h>
#include <linux/sched/mm.h>
#include <linux/pid.h>
#include <linux/uaccess.h>
static int selected;
static unsigned int threshold_mb=64;
module_param(threshold_mb,uint,0644);
static struct proc_dir_entry *entry;
static int show(struct seq_file *s,void *v){
 struct sysinfo i; struct pid *pid; struct task_struct *t; struct mm_struct *mm; unsigned long rss; int id=READ_ONCE(selected);
 si_meminfo(&i);
 seq_printf(s,"ZENOVIX Linux | Group 5\nTotal RAM: %lu KB\nFree RAM: %lu KB\nMemory threshold: %u MB\n",i.totalram*(PAGE_SIZE/1024),i.freeram*(PAGE_SIZE/1024),READ_ONCE(threshold_mb));
 if(!id){seq_puts(s,"No process selected\n");return 0;}
 pid=find_get_pid(id); if(!pid)return -ESRCH;
 t=get_pid_task(pid,PIDTYPE_PID);put_pid(pid);if(!t)return -ESRCH;
 mm=get_task_mm(t);if(!mm){put_task_struct(t);return -EINVAL;}
 mmap_read_lock(mm);rss=get_mm_rss(mm);
 seq_printf(s,"PID: %d\nVirtual KB: %lu\nResident pages: %lu\nResident KB: %lu\nMemory areas: %d\nMinor faults: %lu\nMajor faults: %lu\n",id,mm->total_vm*(PAGE_SIZE/1024),rss,rss*(PAGE_SIZE/1024),mm->map_count,READ_ONCE(t->min_flt),READ_ONCE(t->maj_flt));
 {struct vm_area_struct *vma; VMA_ITERATOR(vmi,mm,0); for_each_vma(vmi,vma) seq_printf(s,"%lx-%lx %c%c%c\n",vma->vm_start,vma->vm_end,vma->vm_flags&VM_READ?'r':'-',vma->vm_flags&VM_WRITE?'w':'-',vma->vm_flags&VM_EXEC?'x':'-');}
 mmap_read_unlock(mm);
 if((u64)rss*PAGE_SIZE>(u64)READ_ONCE(threshold_mb)*1024*1024)pr_warn_ratelimited("ZENOVIX: PID %d exceeds memory threshold\n",id);
 mmput(mm);put_task_struct(t);return 0;
}
static int op(struct inode *i,struct file *f){return single_open(f,show,NULL);}
static ssize_t wr(struct file *f,const char __user *b,size_t n,loff_t *o){char buf[32];int id;if(!n||n>=sizeof(buf))return -EINVAL;if(copy_from_user(buf,b,n))return -EFAULT;buf[n]=0;if(kstrtoint(buf,10,&id)||id<0)return -EINVAL;WRITE_ONCE(selected,id);return n;}
static const struct proc_ops ops={.proc_open=op,.proc_read=seq_read,.proc_write=wr,.proc_lseek=seq_lseek,.proc_release=single_release};
static int __init start(void){entry=proc_create("memstat_g5",0600,NULL,&ops);return entry?0:-ENOMEM;}
static void __exit stop(void){proc_remove(entry);}
module_init(start);module_exit(stop);MODULE_LICENSE("GPL");MODULE_DESCRIPTION("ZENOVIX memory monitor");
