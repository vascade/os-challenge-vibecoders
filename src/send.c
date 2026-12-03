#include "common.h"

#define LONESHA256_STATIC
#include "lonesha256.h"

void send_data(int client_fd, uint64_t start_num, uint64_t end_num, unsigned char hash[32]) {
    uint64_t num;

    // checks if it exists in cache already
    if (cache_get(hash, &num, sizeof num) == (ssize_t)sizeof num) {
        if (num >= start_num && num <= end_num) {
            uint64_t ret_num = htobe64(num);
            if (write(client_fd, &ret_num, sizeof ret_num)) {
                perror("write");
            }
        }
        return;
    }
    // Encrypt and compare.
    unsigned char out[32];

    for (uint64_t i = start_num; i <= end_num; i++) {
        if (lonesha256(out, (const unsigned char *)&i, sizeof(i))) {
            printf("TEST %" PRIu64 ": ERROR\n", i);
        } else if (memcmp(out, hash, sizeof(out)) == 0) {
            printf("TEST %" PRIu64 ": PASSED\n", i);

            cache_put(hash, &i, sizeof i); //puts it in the cache

            const uint64_t ret_num = htobe64(i);
            if (write(client_fd, &ret_num, sizeof(ret_num)) > 0) {
                perror("write error");
            }
            break;
        }
    }
    return;
}