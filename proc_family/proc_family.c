#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/sched/signal.h>
#include <linux/pid.h>

static int pid = 1;
module_param(pid, int, 0644);
MODULE_PARM_DESC(pid, "PID of the target process");

static int __init proc_family_init(void)
{
    struct task_struct *task;
    struct task_struct *parent;
    struct task_struct *child;
    struct list_head *list;

    task = pid_task(find_vpid(pid), PIDTYPE_PID);
    if (!task) {
        printk(KERN_INFO "Cannot find process with pid=%d\n", pid);
        return -ESRCH;
    }

    printk(KERN_INFO "==== process family module loaded ====\n");
    printk(KERN_INFO "Target Process: comm=%s pid=%d state=%ld prio=%d\n",
           task->comm, task->pid, task->__state, task->prio);

    /* 父进程 */
    parent = task->real_parent;
    if (parent) {
        printk(KERN_INFO "Parent: comm=%s pid=%d state=%ld\n",
               parent->comm, parent->pid, parent->__state);
    }

    /* 兄弟进程：遍历父进程的 children 链表，跳过自己 */
    if (parent) {
        printk(KERN_INFO "Siblings:\n");
        list_for_each(list, &parent->children) {
            child = list_entry(list, struct task_struct, sibling);
            if (child->pid != task->pid) {
                printk(KERN_INFO "  comm=%s pid=%d state=%ld\n",
                       child->comm, child->pid, child->__state);
            }
        }
    }

    /* 子进程 */
    printk(KERN_INFO "Children:\n");
    list_for_each(list, &task->children) {
        child = list_entry(list, struct task_struct, sibling);
        printk(KERN_INFO "  comm=%s pid=%d state=%ld\n",
               child->comm, child->pid, child->__state);
    }

    return 0;
}

static void __exit proc_family_exit(void)
{
    printk(KERN_INFO "==== process family module unloaded ====\n");
}

module_init(proc_family_init);
module_exit(proc_family_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("your_name");
MODULE_DESCRIPTION("Show process family info by pid");
