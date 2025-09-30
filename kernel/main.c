#include <stdio.h>
#include <string.h>
#include "config_parser.h"
#include "cli_interface.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        rami_cli_show_help();
        return 1;
    }

    if (!rami_config_load("config/rami.conf")) {
        fprintf(stderr, "RAMI: Failed to load configuration.\n");
        return 1;
    }

    return rami_cli_dispatch(argv[1], argc - 2, &argv[2]);
}
