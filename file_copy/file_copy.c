#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define BUF_SIZE 1024

static char *src = NULL;
static char *dst = NULL;

module_param(src, charp, 0644);
MODULE_PARM_DESC(src, "source file path");

module_param(dst, charp, 0644);
MODULE_PARM_DESC(dst, "destination file path");

static int __init file_copy_init(void)
{
    struct file *src_file = NULL;
    struct file *dst_file = NULL;
    char *buf = NULL;
    loff_t src_pos = 0;
    loff_t dst_pos = 0;
    ssize_t bytes_read, bytes_written;
    int ret = 0;

    printk(KERN_INFO "file_copy: module loaded\n");

    if (!src || !dst) {
        printk(KERN_ERR "file_copy: please provide src and dst parameters\n");
        return -EINVAL;
    }

    printk(KERN_INFO "file_copy: src=%s, dst=%s\n", src, dst);

    buf = kmalloc(BUF_SIZE, GFP_KERNEL);
    if (!buf) {
        printk(KERN_ERR "file_copy: kmalloc failed\n");
        return -ENOMEM;
    }

    src_file = filp_open(src, O_RDONLY, 0);
    if (IS_ERR(src_file)) {
        printk(KERN_ERR "file_copy: cannot open source file: %s\n", src);
        ret = PTR_ERR(src_file);
        src_file = NULL;
        goto out;
    }

    dst_file = filp_open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (IS_ERR(dst_file)) {
        printk(KERN_ERR "file_copy: cannot open destination file: %s\n", dst);
        ret = PTR_ERR(dst_file);
        dst_file = NULL;
        goto out;
    }

    while ((bytes_read = kernel_read(src_file, buf, BUF_SIZE, &src_pos)) > 0) {
        bytes_written = kernel_write(dst_file, buf, bytes_read, &dst_pos);
        if (bytes_written < 0) {
            printk(KERN_ERR "file_copy: write failed\n");
            ret = bytes_written;
            goto out;
        }

        if (bytes_written != bytes_read) {
            printk(KERN_ERR "file_copy: partial write\n");
            ret = -EIO;
            goto out;
        }
    }

    if (bytes_read < 0) {
        printk(KERN_ERR "file_copy: read failed\n");
        ret = bytes_read;
        goto out;
    }

    printk(KERN_INFO "file_copy: copy completed successfully\n");

out:
    if (src_file)
        filp_close(src_file, NULL);
    if (dst_file)
        filp_close(dst_file, NULL);
    kfree(buf);

    return ret;
}

static void __exit file_copy_exit(void)
{
    printk(KERN_INFO "file_copy: module unloaded\n");
}

module_init(file_copy_init);
module_exit(file_copy_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("reden");
MODULE_DESCRIPTION("Kernel module for copying files");

