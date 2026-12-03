#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "cache.h"

#define CACHE_SLOTS 4096 //must be power of two

typedef struct {
    unsigned char key[CACHE_KEY_LEN];
    unsigned char *data; 
    size_t len;
} Slot;

static Slot slots[CACHE_SLOTS];
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static Slot *slot_for(const unsigned char *key) {
    uint64_t x;
    memcpy(&x, key, sizeof x);
    return &slots[x & (CACHE_SLOTS - 1)];
}

int cache_put(const unsigned char key[CACHE_KEY_LEN], const void *data, size_t len) {
    unsigned char *copy = malloc(len ? len : 1);
    if (!copy) return -1;
    if (len) memcpy(copy, data, len);

    Slot *s = slot_for(key);
    pthread_mutex_lock(&lock);
    unsigned char *old = s->data;
    memcpy(s->key, key, CACHE_KEY_LEN);
    s->data = copy;
    s->len = len;
    pthread_mutex_unlock(&lock);

    free(old);
    return 0;
}

ssize_t cache_get(const unsigned char key[CACHE_KEY_LEN], void *out, size_t cap) {
    ssize_t n = -1;
    Slot *s = slot_for(key);

    pthread_mutex_lock(&lock);
    if (s->data && memcmp(s->key, key, CACHE_KEY_LEN) == 0 && s->len <= cap) {
        if (s->len) memcpy(out, s->data, s->len);
        n = (ssize_t)s->len;
    }
    pthread_mutex_unlock(&lock);
    return n;
}

void cache_clear(void) {
    pthread_mutex_lock(&lock);
    for (size_t i = 0; i < CACHE_SLOTS; i++) {
        free(slots[i].data);
        slots[i].data = NULL;
    }
    pthread_mutex_unlock(&lock);
}

