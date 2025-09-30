#ifndef RAMI_ALLOC_H
#define RAMI_ALLOC_H

#include <stddef.h>

typedef enum {
    RAMI_USAGE_HOT,
    RAMI_USAGE_COLD,
    RAMI_USAGE_EPHEMERAL
} RAMIUsageType;

typedef struct {
    void *ptr;
    size_t size;
    RAMIUsageType usage;
} RAMIAllocation;

void rami_init_allocator();
void rami_shutdown_allocator();
RAMIAllocation rami_alloc(size_t size, RAMIUsageType usage);
void rami_free(RAMIAllocation alloc);

#endif // RAMI_ALLOC_H
