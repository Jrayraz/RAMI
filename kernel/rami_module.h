
#ifndef RAMI_MODULE_H
#define RAMI_MODULE_H

#include <linux/ioctl.h>

struct redirect_data {
    unsigned long addr;
    void *new_page;
};

#define RAMI_IOCTL_MAGIC 'r'

#define RAMI_IOCTL_REDIRECT_PAGE _IOW(RAMI_IOCTL_MAGIC, 1, struct redirect_data)
#define RAMI_IOCTL_ALLOC_PAGE _IOR(RAMI_IOCTL_MAGIC, 2, void *)
#define RAMI_IOCTL_FREE_PAGE _IOW(RAMI_IOCTL_MAGIC, 3, void *)

#endif // RAMI_MODULE_H
