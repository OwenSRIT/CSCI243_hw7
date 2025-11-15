#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "KStream.h"

#define keylen 8;

int main(int argc, char *argv[]) {
  if (argc != 5) {
    fprintf(stderr,
            "usage: mcrypt key-file in-file #-of-characters [ out-file | - ]");
    EXIT_FAILURE;
  }
  FILE *key_file = fopen(argv[1], "r");
  uint8_t *key = malloc(sizeof(uint8_t) * keylen);
  fread(key, sizeof(uint8_t), keylen, FILE *);
  fclose(key_file);
  kstream_t *kstream = ks_create(uint8_t *key);
}
