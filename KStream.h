#include <stdint.h>
#include <stdlib.h>

typedef struct kstream_s kstream_t;

kstream_t *ks_create(uint8_t *key);

uint8_t ks_translate(kstream_t *kstream, uint8_t *in_bytes, uint8_t *out_bytes,
                     int num);

void ks_destroy(kstream_t *kstream);
