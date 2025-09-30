#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BLOCKS 1024

typedef struct {
    unsigned long access_count;
    time_t last_access;
} MemoryBlockStats;

static MemoryBlockStats heatmap[MAX_BLOCKS];

void rami_heatmap_record_access(int block_id) {
    if (block_id < 0 || block_id >= MAX_BLOCKS) return;
    heatmap[block_id].access_count++;
    heatmap[block_id].last_access = time(NULL);
}

void rami_heatmap_dump_csv(const char *path) {
    FILE *fp = fopen(path, "w");
    if (!fp) {
        perror("RAMI: Failed to write heatmap");
        return;
    }

    fprintf(fp, "block_id,access_count,last_access\n");
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (heatmap[i].access_count > 0) {
            fprintf(fp, "%d,%lu,%ld\n", i,
                    heatmap[i].access_count,
                    heatmap[i].last_access);
        }
    }

    fclose(fp);
    printf("RAMI: Heatmap written to %s\n", path);
}
