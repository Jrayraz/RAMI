#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config_parser.h"
#include "../../core/lib/dedup.h"

// CLI help
int rami_cli_show_help() {
    printf("RAMI CLI Commands:\n");
    printf("  ram-pool <size>    - Deduplicate RAM pool (in GB)\n");
    printf("  resolve <block>    - Resolve reference block to original\n");
    return 0;
}

// Resolve command
int rami_cli_resolve_block(const char *block_arg) {
    RAMIConfig* config = rami_config_get();
    char index_map_path[256];
    snprintf(index_map_path, sizeof(index_map_path), "%s/rami_index.map", config->dedup_storage_path);
    size_t block_index = atoi(block_arg);
    FILE *fp = fopen(index_map_path, "r");
    if (!fp) {
        perror("Failed to open index file");
        return 1;
    }

    size_t ref_index = block_index;
    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        size_t src, ref;
        if (sscanf(line, "BLOCK %zu -> REF %zu", &src, &ref) == 2) {
            if (src == block_index) {
                ref_index = ref;
                break;
            }
        }
    }
    fclose(fp);

    printf("Block %zu resolves to original block %zu\n", block_index, ref_index);
    return 0;
}

// Main dispatch
int rami_cli_dispatch(const char *cmd, int argc, char *argv[]) {
    rami_config_load(NULL); // Load default config
    RAMIConfig* config = rami_config_get();

    if (strcmp(cmd, "resolve") == 0 && argc == 1) {
        return rami_cli_resolve_block(argv[0]);
    }

    if (strcmp(cmd, "ram-pool") == 0 && argc == 1) {
        rami_deduplicate_cycle(config->dedup_storage_path);
        return 0;
    }

    return rami_cli_show_help();
}
