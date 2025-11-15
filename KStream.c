#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "KStream.h"

#define stream_size 256
#define keylen 8

typedef struct kstream_s {
  uint8_t *stream;
  int i;
  int j;
} kstream_t;

kstream_t *ks_create(uint8_t *key) {
  kstream_t *kstream = malloc(sizeof(kstream_t));
  kstream->stream = malloc(sizeof(uint8_t) * stream_size);
  kstream->i = 0;
  kstream->j = 0;
  for (; kstream->i < stream_size; kstream->i++) {
    kstream->stream[kstream->i] = kstream->i;
  }
  kstream->j = 0;
  for (; kstream->i < stream_size; kstream->i++) {
    kstream->j =
        (kstream->j + kstream->stream[kstream->i] + key[kstream->i % keylen]) %
        stream_size;
    uint8_t temp = kstream->stream[kstream->j];
    kstream->stream[kstream->j] = kstream->stream[kstream->i];
    kstream->stream[kstream->i] = temp;
  }
  for (int i = 0; i <= 1024; i++) {
    kstream->i = (kstream->i + 1) % 256;
    kstream->j = (kstream->j + kstream->stream[kstream->i]) % 256;
    uint8_t temp = kstream->stream[kstream->j];
    kstream->stream[kstream->j] = kstream->stream[kstream->i];
    kstream->stream[kstream->i] = temp;
  }
  return kstream;
}

uint8_t next_byte(kstream_t *kstream) {
  kstream->i = 0;
  kstream->j = 0;
  kstream->i = (kstream->i + 1) % 256;
  kstream->j = (kstream->j + kstream->stream[kstream->i]) % 256;
  uint8_t temp = kstream->stream[kstream->j];
  kstream->stream[kstream->j] = kstream->stream[kstream->i];
  kstream->stream[kstream->i] = temp;
  uint8_t byte =
      kstream
          ->stream[(kstream->stream[kstream->i] + kstream->stream[kstream->j]) %
                   256];
  return byte;
}

void kstream_primer(kstream_t *kstream) {
  for (int i = 0; i <= 1024; i++) {
    uint8_t byte = next_byte(kstream);
  }
}

void translate(kstream_t *kstream, uint8_t *in_bytes, uint8_t *out_bytes,
               int num) {
  for (int i = 0; i < num; i++) {
    out_bytes[i] = in_bytes[i] ^ next_byte(kstream);
  }
}
