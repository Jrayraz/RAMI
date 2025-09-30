#include <lz4.h>
#include <stdio.h>

int compress_lz4(const unsigned char *input, size_t input_len,
                 unsigned char *output, size_t *output_len) {
    int compressed_size = LZ4_compress_default((const char *)input,
                                               (char *)output,
                                               input_len,
                                               *output_len);
    if (compressed_size <= 0) return -1;
    *output_len = compressed_size;
    return 0;
}

int decompress_lz4(const unsigned char *input, size_t input_len,
                   unsigned char *output, size_t output_len) {
    int decompressed_size = LZ4_decompress_safe((const char *)input,
                                                (char *)output,
                                                input_len,
                                                output_len);
    return decompressed_size < 0 ? -1 : decompressed_size;
}
