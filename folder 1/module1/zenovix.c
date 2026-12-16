#include <linux/syscalls.h>
#include <linux/sched.h>
#include <linux/uaccess.h>
struct zen_process { int pid, tgid, nice; char comm[16]; };
struct zen_group { unsigned int group, rr_ms, threshold_mb, buffer_bytes; };
SYSCALL_DEFINE1(zen_process, struct zen_process __user *, out)
{
    struct zen_process p = { .pid = task_pid_vnr(current), .tgid = task_tgid_vnr(current), .nice = task_nice(current) };
    get_task_comm(p.comm, current);
    if (!out) return -EINVAL;
    return copy_to_user(out, &p, sizeof(p)) ? -EFAULT : 0;
}
SYSCALL_DEFINE1(zen_group, struct zen_group __user *, out)
{
    struct zen_group g = {5, 100, 64, 2048};
    if (!out) return -EINVAL;
    return copy_to_user(out, &g, sizeof(g)) ? -EFAULT : 0;
}
