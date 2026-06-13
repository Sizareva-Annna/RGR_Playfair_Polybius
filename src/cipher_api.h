#ifndef CIPHER_API_H
#define CIPHER_API_H

#ifdef __cplusplus
extern "C" {
#endif

typedef const char* (*cipher_name_func)();
typedef const char* (*cipher_encrypt_func)(const char* text, const char* key);
typedef const char* (*cipher_decrypt_func)(const char* text, const char* key);

const char* cipher_name();
const char* cipher_encrypt(const char* text, const char* key);
const char* cipher_decrypt(const char* text, const char* key);

#ifdef __cplusplus
}
#endif

#endif
