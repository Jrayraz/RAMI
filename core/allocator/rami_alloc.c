
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "rami_alloc.h"
#include "../../kernel/rami_module.h"
#include "../telemetry/metrics_collector.c"
#include "usage_profiler.c"

static int rami_fd = -1;

void rami_init_allocator() {
    rami_fd = open("/dev/rami", O_RDWR);
    if (rami_fd < 0) {
        perror("Failed to open /dev/rami");
    }
}

void rami_shutdown_allocator() {
    if (rami_fd >= 0) {
        close(rami_fd);
    }
}

RAMIAllocation rami_alloc(size_t size, RAMIUsageType usage) {
    RAMIAllocation alloc;
    alloc.size = size;
    alloc.usage = usage;

    if (rami_fd < 0) {
        // Fallback to malloc if the device is not available
        alloc.ptr = malloc(size);
    } else {
        if (ioctl(rami_fd, RAMI_IOCTL_ALLOC_PAGE, &alloc.ptr) < 0) {
            perror("RAMI_IOCTL_ALLOC_PAGE failed");
            alloc.ptr = NULL;
        }
    }

    if (alloc.ptr) {
        rami_metrics_increment_allocations();
        rami_profile_allocation(&alloc);
    }

    return alloc;
}

void rami_free(RAMIAllocation alloc) {
    if (!alloc.ptr) {
        return;
    }

    if (rami_fd < 0) {
        free(alloc.ptr);
    } else {
        if (ioctl(rami_fd, RAMI_IOCTL_FREE_PAGE, &alloc.ptr) < 0) {
            perror("RAMI_IOCTL_FREE_PAGE failed");
        }
    }
}
