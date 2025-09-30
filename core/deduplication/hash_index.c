#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

#define MAX_INDEX 100000

typedef struct {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    size_t offset;
} HashEntry;

static HashEntry index[MAX_INDEX];
static size_t index_count = 0;

int hash_index_add(const unsigned char *data, size_t len, size_t offset) {
    if (index_count >= MAX_INDEX) return -1;

    unsigned char digest[SHA256_DIGEST_LENGTH];
    SHA256(data, len, digest);

    memcpy(index[index_count].hash, digest, SHA256_DIGEST_LENGTH);
    index[index_count].offset = offset;
    index_count++;
    return 0;
}

int hash_index_lookup(const unsigned char *data, size_t len, size_t *out_offset) {
    unsigned char digest[SHA256_DIGEST_LENGTH];
    SHA256(data, len, digest);

    for (size_t i = 0; i < index_count; i++) {
        if (memcmp(index[i].hash, digest, SHA256_DIGEST_LENGTH) == 0) {
            *out_offset = index[i].offset;
            return 1;
        }
    }
    return 0;
}

