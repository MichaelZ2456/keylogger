#include "rsa.h"
#include <stdlib.h>
#include <string.h>

// Funkcje matematyczne (prywatne)
static unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while(b != 0) {
        unsigned long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

static unsigned long long mod_pow(unsigned long long base, 
                                   unsigned long long exp, 
                                   unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;
    
    while(exp > 0) {
        if(exp & 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

// Rozszerzony algorytm Euklidesa do znajdowania modularnego odwrotności
static unsigned long long mod_inverse(unsigned long long e, 
                                       unsigned long long phi) {
    long long t1 = 0, t2 = 1;
    long long r1 = phi, r2 = e;
    
    while(r2 != 0) {
        long long q = r1 / r2;
        long long r = r1 - q * r2;
        long long t = t1 - q * t2;
        
        r1 = r2; r2 = r;
        t1 = t2; t2 = t;
    }
    
    if(r1 != 1) return 0;  // Nie istnieje
    
    if(t1 < 0) t1 += phi;
    return (unsigned long long)t1;
}

// Sprawdzenie czy liczba jest pierwsza (dla małych liczb)
static int is_prime(int n) {
    if(n <= 1) return 0;
    if(n <= 3) return 1;
    if(n % 2 == 0 || n % 3 == 0) return 0;
    
    for(int i = 5; i * i <= n; i += 6) {
        if(n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

// Generowanie kluczy RSA
void rsa_generate_keys(RSAKey *key, int p, int q) {
    if(!is_prime(p) || !is_prime(q)) {
        printf("Błąd: p i q muszą być liczbami pierwszymi!\n");
        return;
    }
    
    // n = p * q
    key->n = (unsigned long long)p * q;
    
    // φ(n) = (p-1)*(q-1)
    unsigned long long phi = (unsigned long long)(p-1) * (q-1);
    
    // Wybierz e (zwykle 65537, ale dla małych liczb używamy mniejszych)
    key->e = 65537;
    while(key->e < phi) {
        if(gcd(key->e, phi) == 1) break;
        key->e += 2;
    }
    
    // Oblicz d (modularny odwrotność e modulo φ(n))
    key->d = mod_inverse(key->e, phi);
    
    printf("🔐 Wygenerowano klucze RSA:\n");
    printf("   n = %llu (moduł)\n", key->n);
    printf("   e = %llu (klucz publiczny)\n", key->e);
    printf("   d = %llu (klucz prywatny)\n", key->d);
}

// Szyfrowanie: c = m^e mod n
unsigned long long rsa_encrypt(unsigned long long message, RSAKey *key) {
    if(message >= key->n) {
        printf("Błąd: Wiadomość za długa dla tego klucza!\n");
        return 0;
    }
    return mod_pow(message, key->e, key->n);
}

// Deszyfrowanie: m = c^d mod n
unsigned long long rsa_decrypt(unsigned long long cipher, RSAKey *key) {
    return mod_pow(cipher, key->d, key->n);
}

// Zapis klucza publicznego
void rsa_save_public_key(RSAKey *key, const char *filename) {
    FILE *f = fopen(filename, "w");
    if(f) {
        fprintf(f, "%llu\n%llu\n", key->n, key->e);
        fclose(f);
        printf("Klucz publiczny zapisany w %s\n", filename);
    }
}

// Zapis klucza prywatnego
void rsa_save_private_key(RSAKey *key, const char *filename) {
    FILE *f = fopen(filename, "w");
    if(f) {
        fprintf(f, "%llu\n%llu\n", key->n, key->d);
        fclose(f);
        printf("Klucz prywatny zapisany w %s\n", filename);
    }
}

// Wczytaj klucz publiczny
void rsa_load_public_key(RSAKey *key, const char *filename) {
    FILE *f = fopen(filename, "r");
    if(f) {
        fscanf(f, "%llu\n%llu\n", &key->n, &key->e);
        key->d = 0;  // Prywatnego nie znamy
        fclose(f);
        printf("Wczytano klucz publiczny: n=%llu, e=%llu\n", key->n, key->e);
    }
}

// Wczytaj klucz prywatny
void rsa_load_private_key(RSAKey *key, const char *filename) {
    FILE *f = fopen(filename, "r");
    if(f) {
        fscanf(f, "%llu\n%llu\n", &key->n, &key->d);
        key->e = 0;  // Publicznego nie znamy
        fclose(f);
        printf("Wczytano klucz prywatny: n=%llu, d=%llu\n", key->n, key->d);
    }
}

// Szyfrowanie tekstu (znak po znaku)
void rsa_encrypt_text(const char *input, FILE *output, RSAKey *key) {
    int len = strlen(input);
    for(int i = 0; i < len; i++) {
        unsigned long long encrypted = rsa_encrypt((unsigned char)input[i], key);
        fprintf(output, "%llu ", encrypted);
    }
    fprintf(output, "\n");
}

// Deszyfrowanie tekstu
void rsa_decrypt_text(FILE *input, char *output, RSAKey *key) {
    unsigned long long cipher;
    int pos = 0;
    
    while(fscanf(input, "%llu", &cipher) == 1) {
        unsigned char decrypted = (unsigned char)rsa_decrypt(cipher, key);
        output[pos++] = decrypted;
    }
    output[pos] = '\0';
}