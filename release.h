#ifndef RELEASE_H
#define RELEASE_H
#include <stddef.h>
#include <stdint.h>

/* A toy software-update check, written for this lab. The "signature" is a
 * keyed checksum: it is NOT cryptography and must never be used as such. */

typedef struct {
    const char    *name;       /* must not be NULL or empty              */
    uint32_t       version;    /* must be newer than the installed one   */
    const uint8_t *payload;    /* must not be NULL                       */
    size_t         length;     /* 1 to MAX_PAYLOAD bytes                 */
    uint32_t       signature;  /* must match sign_release()              */
} release_t;

#define MAX_PAYLOAD 4096u

uint32_t sign_release(const release_t *r, uint32_t key);

/* Returns 0 if the release may be installed, -1 if it must be rejected.
 * A NULL release must be rejected. */
int verify_release(const release_t *r, uint32_t installed, uint32_t key);

#endif
