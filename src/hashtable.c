/* 
 * hashtable implementation:
 * Array of cells,
 * each cell points to a linked list
 */

#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "hashtable.h"
#include "hash.h"

struct cell *init_cell() {
  struct cell *c = malloc(sizeof(struct cell));
  if (c == NULL) {
    fprintf(stderr, "Error allocating memory for cell\n");
    exit(1);
  }
  c->next = NULL;
  c->byte_size = 0;
  c->value = NULL;
  c->hash = 0;
  return c;
}

bool equals_cell(struct cell *c1, struct cell *c2) {
  if (c1 == NULL || c2 == NULL) {
    return false;
  }
  if (c1->byte_size != c2->byte_size) {
    return false;
  }
  if(c1->hash != c2->hash) {
    return false;
  }
  return memcmp(c1->value, c2->value, c1->byte_size) == 0;
}

struct hashtable *init_set() {
  struct hashtable *set = malloc(sizeof(struct hashtable));
  if (set == NULL) {
    fprintf(stderr, "Error allocating memory for hashtable\n");
    exit(1);
  }
  set->cell_array = calloc(INIT_SIZE, sizeof(struct cell*));
  if (set->cell_array == NULL) {
    fprintf(stderr, "Error allocating memory for hashtable cell array\n");
    exit(1);
  }
  set->size = INIT_SIZE;
  set->mask = INIT_SIZE - 1;
  set->count = 0;
  return set;
}

int insert_cell(struct hashtable *set, struct cell *new_c) {
  /* takes a cell whose hash has already been computed
   * Ensures unicity of values, but does not throw any
   * warning or error 
   *
   * After finding the index of the cell_array, we 
   * add the new cell at the tail of that linked list.
   */
  struct cell *c = set->cell_array[new_c->hash & set->mask]; // ie % size
  if (NULL == c) {
    // new cell must be inserted before resizing
    // printf("inserting cell with adress %p\n", new_c);
    set->cell_array[new_c->hash & set->mask] = new_c; // ie % size
  }
  else{
    while (c->next != NULL) {
      // check for identity to insure uniqueness
      if (equals_cell(c, new_c)) { 
        free(new_c->value);
        free(new_c);
        // FIX : not check when resizing
        return -1;
      }
      c = c->next;
    }
    if (equals_cell(c, new_c)) { 
      free(new_c->value);
      free(new_c);
      // FIX : not check when resizing
      return -1;
    }
    // printf("inserting cell with adress %p after cell with adress %p\n", new_c, c);
    c->next = new_c;
  }
  set->count ++;
  if (set->count > set->size) {
    resize(set);
  }
  return 0;
}

void resize(struct hashtable *set) {
  /* Call this function when set population is over threshold.
   * Will allocate a new array for cells, twice as large.
   * Will reinsert all existing cells in the new array.
   */
  set->count = 0; // will be recomputed during reinsertion
  uint64_t old_size = set->size;
  set->size = old_size << 1;
  set->mask = set->mask << 1;
  set->mask ++;
  struct cell **save_cell_ptr = set->cell_array;
  set->cell_array = calloc(set->size, sizeof (struct cell *));
  if (set->cell_array == NULL) {
    fprintf(stderr, "Error allocating memory for hashtable cell array during resize\n");
    exit(1);
  }
  // reinsert all existing cells

  for (uint64_t i = 0; i < old_size; i ++) {
    struct cell *current = save_cell_ptr[i];
    while (current != NULL) {
      struct cell *temp = current->next;
      current->next = NULL;
      insert_cell(set, current);
      current = temp;
    }
  }
  free(save_cell_ptr);
} 

     
void compute_hash(struct cell *c, size_t byte_size) {
  c->hash = hash((char *)c->value, byte_size, PRIME);
}

int add(struct hashtable *set, void *v, size_t byte_size) {
  if (set == NULL || v == NULL) {
    return -1; // error
  }
  // init new cell, compute its hash, then add to cell_array
  struct cell *c = init_cell();
  c->value = malloc(byte_size);
  if (c->value == NULL) {
    fprintf(stderr, "Error allocating memory for cell value\n");
    exit(1);
  }
  c->byte_size = byte_size;
  memcpy(c->value, v, byte_size);
  compute_hash(c, byte_size);
  return insert_cell(set, c);
}


int contains(struct hashtable *set, void *v, size_t byte_size) {
  if (set == NULL || v == NULL) {
    return -1; // error
  }
  uint64_t h = hash((char *)v, byte_size, PRIME);
  struct cell *c = set->cell_array[h & set->mask]; // ie % size
  while (c != NULL) {
    if (c->byte_size == byte_size && memcmp(c->value, v, byte_size) == 0) {
      return 1; // found
    }
    c = c->next;
  }
  return 0; // not found
}

void remove_value(struct hashtable *set, void *v, size_t byte_size) {
  if (set == NULL || v == NULL) {
    return; // error
  }
  uint64_t h = hash((char *)v, byte_size, PRIME);
  struct cell *c = set->cell_array[h & set->mask]; // ie % size
  struct cell *prev = NULL;
  while (c != NULL) {
    if (c->byte_size == byte_size && memcmp(c->value, v, byte_size) == 0) {
      // found -> remove it from linked list
      if (prev == NULL) {
        // first element of the linked list
        set->cell_array[h & set->mask] = c->next;
        if (c->next == NULL) {
          // linked list is now empty
          set->count --;
        }
      } else {
        prev->next = c->next;
      }
      free(c->value); // free stored value
      free(c);
      return;
    }
    prev = c;
    c = c->next;
  }
}

void free_set(struct hashtable **set) {
  if (set == NULL || *set == NULL) {
    return;
  }
  struct hashtable *s = *set;
  for (uint64_t i = 0; i < s->size; i += 1) {
    struct cell *c = s->cell_array[i];
    while (c != NULL) {
      struct cell *temp = c->next;
      free(c->value); // free stored value
      free(c);
      c = temp;
    }
  }
  free(s->cell_array);
  free(s);

  *set = NULL;
}

void print_set(struct hashtable *set) {
  if (set == NULL) {
    printf("Set is NULL\n");
    return;
  }
  printf("Hashtable size: %lu, count: %lu\n", set->size, set->count);
  for (uint64_t i = 0; i < set->size; i += 1) {
    struct cell *c = set->cell_array[i];
    if (c != NULL) {
      printf("Index %lu: ", i);
      while (c != NULL) {
        printf("%s -> ", (char *)c->value);
        c = c->next;
      }
      printf("NULL\n");
    }
  }
}
