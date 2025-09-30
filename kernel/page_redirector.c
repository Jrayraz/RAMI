
#include <linux/module.h>
#include <linux/mm.h>
#include <linux/highmem.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include "rami_module.h"

MODULE_LICENSE("GPL");

int rami_redirect_page(struct vm_area_struct *vma, unsigned long addr, void *new_page) {
    if (remap_pfn_range(vma, addr, page_to_pfn(virt_to_page(new_page)), PAGE_SIZE, vma->vm_page_prot)) {
        printk(KERN_ERR "RAMI: remap_pfn_range failed.\n");
        return -EFAULT;
    }

    printk(KERN_INFO "RAMI: Page at 0x%lx redirected.\n", addr);
    return 0;
}
