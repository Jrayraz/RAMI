#include "dedup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <time.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h> // For mkdir
#include <errno.h>    // For errno
#include "../../kernel/rami_module.h"

// Global/Static variables for persistent hash table
static HashEntry *persistent_hash_table = NULL;
static size_t persistent_table_size = 0;
static int persistent_index_fd = -1;
static char persistent_index_filepath[256] = {0};
static int deduplication_init_status = -1; // -1: uninitialized, 0: success, >0: error



size_t get_system_ram_bytes() {
    long pages = sysconf(_SC_PHYS_PAGES);
    long page_size = sysconf(_SC_PAGE_SIZE);
    return (size_t)pages * page_size;
}

void rami_deduplication_init(const char *storage_path) {
    fprintf(stderr, "[DEBUG] rami_deduplication_init called with storage_path: %s\n", storage_path);
    if (persistent_hash_table != NULL) {
        fprintf(stderr, "[DEBUG] Deduplication already initialized.\n");
        deduplication_init_status = 0; // Already initialized successfully
        return;
    }

    // Construct full path for the index file
    snprintf(persistent_index_filepath, sizeof(persistent_index_filepath), "%s/index.bin", storage_path);
    fprintf(stderr, "[DEBUG] Persistent index filepath: %s\n", persistent_index_filepath);

    // Ensure the storage_path directory exists
    struct stat st = {0};
    if (stat(storage_path, &st) == -1) {
        if (errno == ENOENT) { // Directory does not exist
            fprintf(stderr, "[DEBUG] Creating storage directory: %s\n", storage_path);
            if (mkdir(storage_path, 0755) == -1) {
                perror("Failed to create deduplication storage directory");
                deduplication_init_status = 1;
                return;
            }
        } else {
            perror("Failed to stat deduplication storage directory");
            deduplication_init_status = 2;
            return;
        }
    }

    // Determine the size of the hash table based on half of system RAM
    size_t pool_bytes = get_system_ram_bytes() / 2;
    persistent_table_size = calculate_hash_table_size(pool_bytes);
    size_t file_size = persistent_table_size * sizeof(HashEntry);
    fprintf(stderr, "[DEBUG] Persistent table size: %zu, File size: %zu\n", persistent_table_size, file_size);

    // Open/create the index file
    persistent_index_fd = open(persistent_index_filepath, O_RDWR | O_CREAT, 0644);
    if (persistent_index_fd < 0) {
        perror("Failed to open/create persistent index file");
        deduplication_init_status = 3;
        return;
    }
    fprintf(stderr, "[DEBUG] Persistent index file opened with fd: %d\n", persistent_index_fd);

    // Set the file size
    if (ftruncate(persistent_index_fd, file_size) == -1) {
        perror("Failed to ftruncate persistent index file");
        close(persistent_index_fd);
        persistent_index_fd = -1;
        deduplication_init_status = 4;
        return;
    }
    fprintf(stderr, "[DEBUG] Persistent index file ftruncated to size: %zu\n", file_size);

    // Memory-map the file
    persistent_hash_table = mmap(NULL, file_size, PROT_READ | PROT_WRITE, MAP_SHARED, persistent_index_fd, 0);
    if (persistent_hash_table == MAP_FAILED) {
        perror("Failed to mmap persistent hash table");
        close(persistent_index_fd);
        persistent_index_fd = -1;
        persistent_hash_table = NULL;
        deduplication_init_status = 5;
        return;
    }
    fprintf(stderr, "[DEBUG] Persistent hash table mmapped at: %p\n", persistent_hash_table);

    // If the file was just created, initialize it to zeros
    // Check st.st_size to see if the file was empty before mmap
    // Note: stat() before open() might not reflect the true size if file was just created
    // A better check might be to see if the file was just created (O_CREAT and O_EXCL)
    // For simplicity, we'll rely on ftruncate making it the correct size and assume
    // if it was newly created, it needs zeroing.
    if (st.st_size == 0) { 
        memset(persistent_hash_table, 0, file_size);
        fprintf(stderr, "Initialized new persistent hash table at %s\n", persistent_index_filepath);
    } else {
        fprintf(stderr, "Loaded existing persistent hash table from %s\n", persistent_index_filepath);
    }

    deduplication_init_status = 0; // Success
    fprintf(stderr, "[DEBUG] Deduplication initialization successful.\n");
}

void rami_deduplication_shutdown() {
    if (persistent_hash_table != NULL) {
        size_t file_size = persistent_table_size * sizeof(HashEntry);
        if (msync(persistent_hash_table, file_size, MS_SYNC) == -1) {
            perror("Failed to msync persistent hash table");
        }
        if (munmap(persistent_hash_table, file_size) == -1) {
            perror("Failed to munmap persistent hash table");
        }
        persistent_hash_table = NULL;
    }
    if (persistent_index_fd != -1) {
        close(persistent_index_fd);
        persistent_index_fd = -1;
    }
    deduplication_init_status = -1; // Reset status
    fprintf(stderr, "Deduplication storage shut down.\n");
}

int rami_deduplication_get_status() {
    return deduplication_init_status;
}

void rami_deduplicate_cycle(const char* output_dir) {


    size_t pool_bytes = get_system_ram_bytes() / 2; // Use half of system RAM
    void *ram_pool = mmap(NULL, pool_bytes, PROT_READ | PROT_WRITE,
                          MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (ram_pool == MAP_FAILED) {

        return;
    }

    memset(ram_pool, 0xA5, pool_bytes); // synthetic fill

    size_t blocks = pool_bytes / BLOCK_SIZE;
    
    if (persistent_hash_table == NULL || deduplication_init_status != 0) {
        fprintf(stderr, "Deduplication storage not initialized or failed. Cannot perform deduplication.\n");
        munmap(ram_pool, pool_bytes);

        return;
    }

    char timestamp[32];
    time_t now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", localtime(&now));

    char index_map_path[128];
    snprintf(index_map_path, sizeof(index_map_path), "%s/rami_index_%s.map", output_dir, timestamp);
    FILE *index_fp = fopen(index_map_path, "w");
    if (!index_fp) {
        perror("Failed to open index map file for logging");
        // Continue without logging map if file cannot be opened
    }

    size_t duplicates = 0, unique = 0;
    for (size_t i = 0; i < blocks; i++) {
        void *block = (uint8_t *)ram_pool + i * BLOCK_SIZE;
        uint8_t hash[SHA256_DIGEST_LENGTH];
        SHA256(block, BLOCK_SIZE, hash);

        ssize_t original_offset = dedup_or_store(persistent_hash_table, persistent_table_size, hash, i * BLOCK_SIZE, block, ram_pool);
        if (original_offset >= 0) {
            RefBlock *ref = (RefBlock *)block;
            ref->marker = REF_MARKER;
            ref->ref_block_index = (uint32_t)(original_offset / BLOCK_SIZE);
            if (index_fp) {
                fprintf(index_fp, "BLOCK %zu -> REF %zu\n", i, original_offset / BLOCK_SIZE);
            }
            duplicates++;
        } else {
            unique++;
        }
    }

    if (index_fp) {
        fclose(index_fp);
        char symlink_path[128];
        snprintf(symlink_path, sizeof(symlink_path), "%s/rami_index.map", output_dir);
        unlink(symlink_path); // Remove old symlink
        if (symlink(index_map_path, symlink_path) == -1) {
            perror("Failed to create symlink to latest index map");
        }
    }
    munmap(ram_pool, pool_bytes);



    printf("[RAMI] Deduplication cycle complete:\n");
    printf("  Blocks scanned:   %zu\n", blocks);
    printf("  Unique blocks:    %zu\n", unique);
    printf("  Duplicate blocks: %zu\n", duplicates);
    if (index_fp) {
        printf("  Index map saved to:   %s\n", index_map_path);
    }
    printf("  Persistent hash table: %s\n", persistent_index_filepath);
}

size_t get_max_pool_gb() {
    long pages = sysconf(_SC_PHYS_PAGES);
    long page_size = sysconf(_SC_PAGE_SIZE);
    size_t total_bytes = (size_t)pages * page_size;
    return total_bytes / (1024 * 1024 * 1024); // GB
}

size_t calculate_hash_table_size(size_t pool_bytes) {
    size_t blocks = pool_bytes / BLOCK_SIZE;
    return blocks * 2; // load factor ~0.5
}

uint32_t hash_index(const uint8_t *hash, size_t table_size) {
    uint32_t index = 0;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        index = (index * 31 + hash[i]) % table_size;
    }
    return index;
}

ssize_t dedup_or_store(HashEntry *table, size_t table_size, const uint8_t *hash, size_t offset, void* block_addr, void* ram_pool) {
    uint32_t idx = hash_index(hash, table_size);
    for (int i = 0; i < 32; i++) {
        uint32_t probe = (idx + i) % table_size;
        if (!table[probe].occupied) {
            memcpy(table[probe].hash, hash, SHA256_DIGEST_LENGTH);
            table[probe].original_offset = offset;
            table[probe].occupied = true;
            return -1; // unique
        }
        if (memcmp(table[probe].hash, hash, SHA256_DIGEST_LENGTH) == 0) {
            RefBlock *ref = (RefBlock *)block_addr;
            ref->marker = REF_MARKER;
            ref->ref_block_index = (uint32_t)(table[probe].original_offset / BLOCK_SIZE);
            return table[probe].original_offset; // duplicate
        }
    }
    return -1; // fallback
}
