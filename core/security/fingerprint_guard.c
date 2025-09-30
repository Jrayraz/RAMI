#include <stdio.h>
#include <string.h>
#include "hash_salt.c"

#define MAX_FINGERPRINTS 10000

typedef struct {
    unsigned char hash[HASH_SIZE];
} Fingerprint;

static Fingerprint fingerprint_db[MAX_FINGERPRINTS];
static int fingerprint_count = 0;

int is_duplicate(const unsigned char *hash) {
    for (int i = 0; i < fingerprint_count; i++) {
        if (memcmp(fingerprint_db[i].hash, hash, HASH_SIZE) == 0) {
            return 1; // Duplicate found
        }
    }
    return 0;
}

int add_fingerprint(const unsigned char *hash) {
    if (fingerprint_count >= MAX_FINGERPRINTS) return -1;
    memcpy(fingerprint_db[fingerprint_count].hash, hash, HASH_SIZE);
    fingerprint_count++;
    return 0;
}
