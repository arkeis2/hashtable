#include <stdint.h>
#include <stdio.h>
#include "hash.h"

/* Implements a hash function.
 * Interface :
 *  in: pointer to a char array
 *      int: size of array
 *      (int: prime number for multiplication)
 *  out: 32 bits key */

uint32_t hash(char* value, uint32_t len, int prime) {
  /* hashage par pilage:
   * multiplies key by constant (important) prime number
   * before adding next char (considered as a 8b int)
   */
  uint32_t key = 0;
  for (uint32_t i = 0; i < len; i++) {
    key *= prime;
    key += value[i];
  }
  return key;
}
