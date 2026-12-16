#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/sched/signal.h>
#include <linux/sched/prio.h>
static int policy=-1;module_param(policy,int,0644);
static struct proc_dir_entry *entry;
static int show(struct seq_file*s,void*v){struct task_struct*t;unsigned int count=0;seq_puts(s,"PID NAME NICE POLICY VOLUNTARY INVOLUNTARY\n");rcu_read_lock();for_each_process(t){char name[TASK_COMM_LEN];int p=READ_ONCE(t->policy);if(policy>=0&&p!=policy)continue;get_task_comm(name,t);seq_printf(s,"%d %s %d %d %lu %lu\n",task_pid_nr(t),name,task_nice(t),p,READ_ONCE(t->nvcsw),READ_ONCE(t->nivcsw));count++;}rcu_read_unlock();seq_printf(s,"Total processes listed: %u\n",count);return 0;}
static int op(struct inode*i,struct file*f){return single_open(f,show,NULL);}
static const struct proc_ops ops={.proc_open=op,.proc_read=seq_read,.proc_lseek=seq_lseek,.proc_release=single_release};
static int __init start(void){entry=proc_create("schedinfo_g5",0444,NULL,&ops);return entry?0:-ENOMEM;}
static void __exit stop(void){proc_remove(entry);}module_init(start);module_exit(stop);MODULE_LICENSE("GPL");
