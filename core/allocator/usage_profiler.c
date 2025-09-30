#include <stdio.h>
#include <stdint.h>
#include "rami_alloc.h"
#include "../telemetry/heatmap_generator.c"
void rami_profile_allocation(RAMIAllocation *alloc) {
    if (!alloc || !alloc->ptr) return;

    int block_id = ((uintptr_t)alloc->ptr >> 12) % 1024; // Page-level granularity
    rami_heatmap_record_access(block_id);

    switch (alloc->usage) {
        case RAMI_USAGE_HOT:
            printf("RAMI: HOT allocation of %zu bytes\n", alloc->size);
            break;
        case RAMI_USAGE_COLD:
            printf("RAMI: COLD allocation of %zu bytes\n", alloc->size);
            break;
        case RAMI_USAGE_EPHEMERAL:
            printf("RAMI: EPHEMERAL allocation of %zu bytes\n", alloc->size);
            break;
    }
}
