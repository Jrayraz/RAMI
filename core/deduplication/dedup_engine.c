#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chunker_cdc.c"
#include "hash_index.c"
#include "bloom_filter.c"

int dedup_process_block(const unsigned char *data, size_t len, size_t offset) {
    size_t cursor = 0;
    while (cursor < len) {
        size_t chunk_len = find_chunk_boundary(&data[cursor], len - cursor);
        if (chunk_len == 0) break;

        if (bloom_check(&data[cursor], chunk_len)) {
            size_t existing_offset;
            if (hash_index_lookup(&data[cursor], chunk_len, &existing_offset)) {
                printf("RAMI: Dedup hit at offset %zu (original at %zu)\n", offset + cursor, existing_offset);
                cursor += chunk_len;
                continue;
            }
        }

        bloom_insert(&data[cursor], chunk_len);
        hash_index_add(&data[cursor], chunk_len, offset + cursor);
        cursor += chunk_len;
    }

    return 0;
}
