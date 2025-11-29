/* 
 * hashtable implementation:
 * Array of cells,
 * each cell points to a linked list
 */

#include <stdlib.h>
#include "hashtable.h"

struct cell *init_cell() {
  struct cell *c = malloc(sizeof(struct cell));
  c->next = NULL; // indicates end of list => does not store key/value pair
  return c;
}

struct hashtable *init_map() {
  struct hashtable *map = malloc(sizeof(struct hashtable));
  map->cell_array = malloc(INIT_SIZE * sizeof(struct cell*));
  for (int i = 0; i < INIT_SIZE; i +=1) {
    map->cell_array[i] = init_cell();
  }
  return map;
}
