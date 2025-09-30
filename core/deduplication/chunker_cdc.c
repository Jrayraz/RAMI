#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define WINDOW_SIZE 64
#define MIN_CHUNK 512
#define AVG_CHUNK 4096
#define MAX_CHUNK 16384
#define MASK (AVG_CHUNK - 1)

static uint32_t rolling_hash(const unsigned char *data, size_t len) {
    uint32_t hash = 0;
    for (size_t i = 0; i < len; i++) hash = (hash << 1) ^ data[i];
    return hash;
}

size_t find_chunk_boundary(const unsigned char *data, size_t len) {
    if (len < MIN_CHUNK) return len;

    for (size_t i = MIN_CHUNK; i < len && i < MAX_CHUNK; i++) {
        uint32_t hash = rolling_hash(&data[i - WINDOW_SIZE], WINDOW_SIZE);
        if ((hash & MASK) == 0) return i;
    }

    return MAX_CHUNK < len ? MAX_CHUNK : len;
}
