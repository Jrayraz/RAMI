#include <linux/module.h>
#include <linux/mm.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include "rami_module.h"

MODULE_LICENSE("GPL");

void* rami_alloc_page(void) {
    struct page *page = alloc_page(GFP_KERNEL);
    if (!page) {
        printk(KERN_WARNING "RAMI: Failed to allocate page.\n");
        return NULL;
    }
    return page_address(page);
}

void rami_free_page(void *addr) {
    struct page *page = virt_to_page(addr);
    __free_page(page);
}
