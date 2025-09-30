#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config_parser.h"
#include "cli_interface.h"
#include "../../core/allocator/rami_alloc.h"

int main(int argc, char *argv[]) {
    rami_init_allocator();
    if (argc < 2) {
        rami_cli_show_help();
        rami_shutdown_allocator();
        return 1;
    }

    const char *config_path = getenv("RAMI_CONFIG_PATH");
    if (!config_path) {
        config_path = "/home/jrrosenbum/RAMI/config"; // fallback absolute path
    }

    if (!rami_config_load(config_path)) {
        fprintf(stderr, "RAMI: Failed to load configuration.\n");
        rami_shutdown_allocator();
        return 1;
    }

    int result = rami_cli_dispatch(argv[1], argc - 2, &argv[2]);
    rami_shutdown_allocator();
    return result;
}
