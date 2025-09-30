#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include <stdbool.h>

typedef struct {
    char log_level[16];
    bool deduplication_enabled;
    bool compression_enabled;
    bool security_enabled;
    int telemetry_port;
    char dedup_storage_path[256];
} RAMIConfig;

bool rami_config_load(const char *path);
RAMIConfig* rami_config_get();

#endif // CONFIG_PARSER_H
