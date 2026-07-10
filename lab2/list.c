#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/sched/signal.h>

static int __init task_list_init(void)
{
    struct task_struct *p;

    printk(KERN_INFO "==== task list module loaded ====\n");
    printk(KERN_INFO "comm\tpid\tstate\tprio\tppid\n");

    for_each_process(p) {
    if (p->mm == NULL) {
        printk(KERN_INFO "%s\t%d\t%ld\t%d\t%d\n",
               p->comm,
               p->pid,
               p->__state,
               p->prio,
               p->real_parent ? p->real_parent->pid : 0);
    }
}

    return 0;
}

static void __exit task_list_exit(void)
{
    printk(KERN_INFO "==== task list module unloaded ====\n");
}

module_init(task_list_init);
module_exit(task_list_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("your_name");
MODULE_DESCRIPTION("List all processes in the system");

