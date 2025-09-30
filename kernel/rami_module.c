
#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/mm.h>
#include "rami_module.h"
#include "memory_hooks.c"
#include "page_redirector.c"

static long rami_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    switch (cmd) {
        case RAMI_IOCTL_ALLOC_PAGE: {
            void *page = rami_alloc_page();
            if (IS_ERR(page)) {
                return PTR_ERR(page);
            }
            if (copy_to_user((void __user *)arg, &page, sizeof(page))) {
                rami_free_page(page);
                return -EFAULT;
            }
            break;
        }
        case RAMI_IOCTL_FREE_PAGE: {
            void *page;
            if (copy_from_user(&page, (void __user *)arg, sizeof(page))) {
                return -EFAULT;
            }
            rami_free_page(page);
            break;
        }
        case RAMI_IOCTL_REDIRECT_PAGE: {
            struct redirect_data data;
            if (copy_from_user(&data, (void __user *)arg, sizeof(data))) {
                return -EFAULT;
            }

            struct mm_struct *mm = get_task_mm(current);
            struct vm_area_struct *vma = find_vma(mm, data.addr);
            if (!vma) {
                return -EFAULT;
            }

            return rami_redirect_page(vma, data.addr, data.new_page);
        }
        default:
            return -ENOTTY;
    }
    return 0;
}

static const struct file_operations rami_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = rami_ioctl,
};

static struct miscdevice rami_misc_device = {
    .minor = MISC_DYNAMIC_MINOR,
    .name = "rami",
    .fops = &rami_fops,
};

static int __init rami_init(void) {
    int ret;
    printk(KERN_INFO "RAMI: Kernel module loaded.\n");
    ret = misc_register(&rami_misc_device);
    if (ret) {
        printk(KERN_ERR "RAMI: Failed to register misc device.\n");
    }
    return ret;
}

static void __exit rami_exit(void) {
    printk(KERN_INFO "RAMI: Kernel module unloaded.\n");
    misc_deregister(&rami_misc_device);
}

module_init(rami_init);
module_exit(rami_exit);
