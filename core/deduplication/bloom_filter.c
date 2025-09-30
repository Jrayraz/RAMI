#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#define BLOOM_SIZE 1000000
#define HASH_COUNT 3

static uint8_t bloom[BLOOM_SIZE];

static uint32_t hash1(const unsigned char *data, size_t len) {
    uint32_t hash = 5381;
    for (size_t i = 0; i < len; i++) hash = ((hash << 5) + hash) + data[i];
    return hash % BLOOM_SIZE;
}

static uint32_t hash2(const unsigned char *data, size_t len) {
    uint32_t hash = 0;
    for (size_t i = 0; i < len; i++) hash = data[i] + (hash << 6) + (hash << 16) - hash;
    return hash % BLOOM_SIZE;
}

static uint32_t hash3(const unsigned char *data, size_t len) {
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < len; i++) hash = (hash ^ data[i]) * 16777619;
    return hash % BLOOM_SIZE;
}

void bloom_insert(const unsigned char *data, size_t len) {
    bloom[hash1(data, len)] = 1;
    bloom[hash2(data, len)] = 1;
    bloom[hash3(data, len)] = 1;
}

int bloom_check(const unsigned char *data, size_t len) {
    return bloom[hash1(data, len)] &&
           bloom[hash2(data, len)] &&
           bloom[hash3(data, len)];
}
