#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../../core/lib/dedup.h"
#include "../../core/allocator/rami_alloc.h"
#include "config_parser.h"

int main() {
    rami_init_allocator();
    rami_config_load(NULL);
    RAMIConfig* config = rami_config_get();

    if (config->deduplication_enabled) {
        rami_deduplication_init(config->dedup_storage_path);
        printf("[RAMI] Daemon started. Deduplicating every 60 seconds.\n");
        while (1) {
            printf("[RAMI] dedup_storage_path: %s\n", config->dedup_storage_path);
            rami_deduplicate_cycle(config->dedup_storage_path);
            sleep(60);
        }
    } else {
        printf("[RAMI] Daemon started, but deduplication is disabled.\n");
        while(1) { // Keep the daemon alive
            sleep(60);
        }
    }

    rami_shutdown_allocator();
    return 0;
}
