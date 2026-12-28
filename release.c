#include "release.h"

static uint32_t mix(uint32_t h, const void *data, size_t n)
{
    const uint8_t *p = data;
    for (size_t i = 0; i < n; i++) {
        h ^= p[i];
        h *= 16777619u;
    }
    return h;
}

uint32_t sign_release(const release_t *r, uint32_t key)
{
    uint32_t h = 2166136261u ^ key;
    for (const char *c = r->name; *c != '\0'; c++)
        h = mix(h, c, 1);
    h = mix(h, &r->version, sizeof r->version);
    return mix(h, r->payload, r->length);
}

static int check_fields(const release_t *r)
{
    if (r == NULL || r->name == NULL || r->name[0] == '\0' || r->payload == NULL)
        return -1;
    return 0;
}

static int check_length(const release_t *r)
{
    return (r->length == 0 || r->length > MAX_PAYLOAD) ? -1 : 0;
}

static int check_version(const release_t *r, uint32_t installed)
{
    return (r->version > installed) ? 0 : -1;
}

static int check_signature(const release_t *r, uint32_t key)
{
    return (sign_release(r, key) == r->signature) ? 0 : -1;
}

int verify_release(const release_t *r, uint32_t installed, uint32_t key)
{
    int err;

    if ((err = check_fields(r)) != 0)
        goto done;
    if ((err = check_length(r)) != 0)
        goto done;
    if ((err = check_version(r, installed)) != 0)
        goto done;
        goto done;
    if ((err = check_signature(r, key)) != 0)
        goto done;

done:
    return err;
}
