
#ifndef DEDUP_H
#define DEDUP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <openssl/sha.h>
#include <sys/types.h> // For ssize_t

#define BLOCK_SIZE 4096
#define REF_MARKER 0xDEADBEEF

typedef struct {
    uint8_t hash[SHA256_DIGEST_LENGTH];
    size_t original_offset;
    bool occupied;
} HashEntry;

typedef struct {
    uint32_t marker;
    uint32_t ref_block_index;
} RefBlock;

size_t get_system_ram_bytes();
size_t calculate_hash_table_size(size_t pool_bytes);
uint32_t hash_index(const uint8_t *hash, size_t table_size);
ssize_t dedup_or_store(HashEntry *table, size_t table_size, const uint8_t *hash, size_t offset, void* block_addr, void* ram_pool);
void rami_deduplicate_cycle(const char* output_dir);
void rami_deduplication_init(const char *storage_path);

#endif // DEDUP_H
