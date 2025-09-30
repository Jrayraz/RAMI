#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "config_parser.h"

#define MAX_LINE 256

static RAMIConfig config;
static char current_section[32] = ""; // To store the current section being parsed

static void parse_line(char *line, const char *filename) {
    // Remove leading/trailing whitespace
    char *trimmed_line = line;
    while (*trimmed_line == ' ' || *trimmed_line == '\t') {
        trimmed_line++;
    }
    char *end = trimmed_line + strlen(trimmed_line) - 1;
    while (end > trimmed_line && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
        *end = '\0';
        end--;
    }

    if (strlen(trimmed_line) == 0 || trimmed_line[0] == '#') { // Empty line or comment
        return;
    }

    if (trimmed_line[0] == '[' && trimmed_line[strlen(trimmed_line) - 1] == ']') { // Section header
        strncpy(current_section, trimmed_line + 1, sizeof(current_section) - 1);
        current_section[strlen(current_section) - 1] = '\0'; // Remove ']'
        return;
    }

    char *key = strtok(trimmed_line, " =");
    char *value = strtok(NULL, " =");

    if (!key || !value) {
        return;
    }

    if (strcmp(filename, "rami.conf") == 0) {
        if (strcmp(current_section, "general") == 0) {
            if (strcmp(key, "log_level") == 0) {
                strncpy(config.log_level, value, sizeof(config.log_level) - 1);
            }
        } else if (strcmp(current_section, "deduplication") == 0) {
            if (strcmp(key, "enabled") == 0) {
                config.deduplication_enabled = strcmp(value, "true") == 0;
            }
        } else if (strcmp(current_section, "compression") == 0) {
            if (strcmp(key, "enabled") == 0) {
                config.compression_enabled = strcmp(value, "true") == 0;
            }
        } else if (strcmp(current_section, "security") == 0) {
            if (strcmp(key, "enabled") == 0) {
                config.security_enabled = strcmp(value, "true") == 0;
            }
        } else if (strcmp(current_section, "telemetry") == 0) {
            if (strcmp(key, "port") == 0) {
                config.telemetry_port = atoi(value);
            }
        }
    }
}

static void parse_dedup_rules(char *line) {
    char *trimmed_line = line;
    while (*trimmed_line == ' ' || *trimmed_line == '\t') {
        trimmed_line++;
    }

    if (strncmp(trimmed_line, "storage_path:", 13) == 0) {
        char *value = trimmed_line + 13;
        while (*value == ' ' || *value == '\t') {
            value++;
        }
        char *end = value + strlen(value) - 1;
        while (end > value && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
            *end = '\0';
            end--;
        }
        strncpy(config.dedup_storage_path, value, sizeof(config.dedup_storage_path) - 1);
    }
}

static bool load_config_file(const char *filepath, const char *filename) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        fprintf(stderr, "RAMI Config Error: Cannot open %s\n", filepath);
        return false;
    }

    // Reset current_section for each file
    current_section[0] = '\0'; 

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), fp)) {
        if (strcmp(filename, "dedup_rules.yaml") == 0) {
            parse_dedup_rules(line);
        } else {
            parse_line(line, filename);
        }
    }

    fclose(fp);
    return true;
}

bool rami_config_load(const char *path) {
    char rami_conf_path[MAX_LINE];
    char dedup_rules_path[MAX_LINE];

    if (path) {
        snprintf(rami_conf_path, sizeof(rami_conf_path), "%s/rami.conf", path);
        snprintf(dedup_rules_path, sizeof(dedup_rules_path), "%s/dedup_rules.yaml", path);
    } else {
        snprintf(rami_conf_path, sizeof(rami_conf_path), "/home/jrrosenbum/RAMI/config/rami.conf");
        snprintf(dedup_rules_path, sizeof(dedup_rules_path), "/home/jrrosenbum/RAMI/config/dedup_rules.yaml");
    }

    // Load rami.conf
    if (!load_config_file(rami_conf_path, "rami.conf")) {
        return false;
    }

    // Load dedup_rules.yaml
    if (!load_config_file(dedup_rules_path, "dedup_rules.yaml")) {
        return false;
    }

    return true;
}

RAMIConfig* rami_config_get() {
    return &config;
}