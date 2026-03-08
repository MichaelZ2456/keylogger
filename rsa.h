#ifndef RSA_H
#define RSA_H

#include <stdio.h>

// Struktura na klucze RSA
typedef struct {
    unsigned long long n;  // Moduł (p * q)
    unsigned long long e;  // Wykładnik publiczny
    unsigned long long d;  // Wykładnik prywatny
} RSAKey;

// Generowanie kluczy
void rsa_generate_keys(RSAKey *key, int prime1, int prime2);

// Szyfrowanie i deszyfrowanie
unsigned long long rsa_encrypt(unsigned long long message, RSAKey *key);
unsigned long long rsa_decrypt(unsigned long long cipher, RSAKey *key);

// Pomocnicze
void rsa_save_public_key(RSAKey *key, const char *filename);
void rsa_save_private_key(RSAKey *key, const char *filename);
void rsa_load_public_key(RSAKey *key, const char *filename);
void rsa_load_private_key(RSAKey *key, const char *filename);

// Dla tekstu
void rsa_encrypt_text(const char *input, FILE *output, RSAKey *key);
void rsa_decrypt_text(FILE *input, char *output, RSAKey *key);

#endif