#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#define SALT_SIZE 16
#define HASH_SIZE 32

int generate_salt(unsigned char *salt) {
    return RAND_bytes(salt, SALT_SIZE);
}

int hash_with_salt(const unsigned char *data, size_t data_len,
                   const unsigned char *salt, unsigned char *out_hash) {
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (!ctx) return -1;

    if (EVP_DigestInit_ex(ctx, EVP_sha256(), NULL) != 1) return -1;
    if (EVP_DigestUpdate(ctx, salt, SALT_SIZE) != 1) return -1;
    if (EVP_DigestUpdate(ctx, data, data_len) != 1) return -1;
    if (EVP_DigestFinal_ex(ctx, out_hash, NULL) != 1) return -1;

    EVP_MD_CTX_free(ctx);
    return 0;
}
