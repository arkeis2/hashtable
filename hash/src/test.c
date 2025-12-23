/* tests for hash module
 * verifies validity, uniformity
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>
#include "hash.h"

# define TABLE_SIZE 32
# define NB_VAL 200
# define THRESHOLD 3.8415
#define PRIME 0x8032503B

bool chi_2(uint32_t *table) {
  // returns True if table holds a uniform distribution,
  float expected = NB_VAL / TABLE_SIZE;
  float sum = 0;
  for (int j = 0; j < TABLE_SIZE; j +=1) {
    sum += (table[j] - expected) * (table[j] - expected);
  }
  return sum / expected  < THRESHOLD;
}


int main() {
  // testing for pilage function
    // verify encoding of key with prime = PRIME
  char val[] = "key";
  uint32_t key = hash(val, 3, PRIME);
  assert(key == 0x784cf6b3);

    // verify distribution  of NB_VAL values over TABLE_SIZE entries
  uint32_t *table = (uint32_t *)malloc(TABLE_SIZE * sizeof(uint32_t));

  for (int i = 0; i < NB_VAL; i +=1) {
    *val = (char) i;
    key = hash(val, sizeof(char), PRIME) % TABLE_SIZE;
    table[key] += 1;
  }
  assert(chi_2(table));
}
