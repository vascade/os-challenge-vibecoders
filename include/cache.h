#ifndef CACHE_H
#define CACHE_H

#include <stddef.h>
#include <sys/types.h>

#define CACHE_KEY_LEN 32   //size of the key

int cache_put(const unsigned char key[CACHE_KEY_LEN], const void *data, size_t len);
ssize_t cache_get(const unsigned char key[CACHE_KEY_LEN], void *out, size_t cap);
void cache_clear(void);

#endif
