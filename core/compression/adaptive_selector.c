#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "compressor_lz4.c"
#include "compressor_zstd.c"

typedef enum {
    COMPRESS_LZ4,
    COMPRESS_ZSTD
} CompressionAlgo;

CompressionAlgo select_algorithm(const unsigned char *data, size_t len) {
    // Simple entropy-based selector (placeholder logic)
    size_t zeroes = 0;
    for (size_t i = 0; i < len; i++) {
        if (data[i] == 0x00) zeroes++;
    }

    double zero_ratio = (double)zeroes / len;
    if (zero_ratio > 0.3) return COMPRESS_LZ4;
    return COMPRESS_ZSTD;
}

int compress_adaptive(const unsigned char *input, size_t input_len,
                      unsigned char *output, size_t *output_len) {
    CompressionAlgo algo = select_algorithm(input, input_len);
    if (algo == COMPRESS_LZ4) {
        return compress_lz4(input, input_len, output, output_len);
    } else {
        return compress_zstd(input, input_len, output, output_len);
    }
}
