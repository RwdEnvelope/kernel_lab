#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/pid.h>
#include <linux/sched/signal.h>
#include <linux/sched/cputime.h>

static int pid = 1;
module_param(pid, int, 0644);
MODULE_PARM_DESC(pid, "PID of target process");

static int __init rusage_pid_init(void)
{
    struct task_struct *task;
    u64 utime_ns = 0, stime_ns = 0;
    unsigned long utime_sec, utime_usec;
    unsigned long stime_sec, stime_usec;

    printk(KERN_INFO "rusage_pid: module loaded, pid=%d\n", pid);

    task = pid_task(find_vpid(pid), PIDTYPE_PID);
    if (!task) {
        printk(KERN_ERR "rusage_pid: cannot find process with pid=%d\n", pid);
        return -ESRCH;
    }

    /* 用户态 / 内核态 CPU 时间 */
    task_cputime_adjusted(task, &utime_ns, &stime_ns);

    utime_sec  = div_u64(utime_ns, 1000000000ULL);
    utime_usec = div_u64(utime_ns % 1000000000ULL, 1000ULL);

    stime_sec  = div_u64(stime_ns, 1000000000ULL);
    stime_usec = div_u64(stime_ns % 1000000000ULL, 1000ULL);

    printk(KERN_INFO "========== Process Resource Usage ==========\n");
    printk(KERN_INFO "Process name : %s\n", task->comm);
    printk(KERN_INFO "PID          : %d\n", task->pid);
    printk(KERN_INFO "User time    : %lu sec %lu usec\n", utime_sec, utime_usec);
    printk(KERN_INFO "System time  : %lu sec %lu usec\n", stime_sec, stime_usec);
    printk(KERN_INFO "Minor faults : %lu\n", task->min_flt);
    printk(KERN_INFO "Major faults : %lu\n", task->maj_flt);
    printk(KERN_INFO "Swap count   : 0\n");
    printk(KERN_INFO "===========================================\n");

    return 0;
}

static void __exit rusage_pid_exit(void)
{
    printk(KERN_INFO "rusage_pid: module unloaded\n");
}

module_init(rusage_pid_init);
module_exit(rusage_pid_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("reden");
MODULE_DESCRIPTION("Show process resource usage by PID on modern kernels");

