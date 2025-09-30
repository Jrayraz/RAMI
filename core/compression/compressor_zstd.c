#include <zstd.h>
#include <stdio.h>

int compress_zstd(const unsigned char *input, size_t input_len,
                  unsigned char *output, size_t *output_len) {
    size_t compressed_size = ZSTD_compress(output, *output_len,
                                           input, input_len, 3);
    if (ZSTD_isError(compressed_size)) return -1;
    *output_len = compressed_size;
    return 0;
}

int decompress_zstd(const unsigned char *input, size_t input_len,
                    unsigned char *output, size_t output_len) {
    size_t decompressed_size = ZSTD_decompress(output, output_len,
                                               input, input_len);
    return ZSTD_isError(decompressed_size) ? -1 : decompressed_size;
}
