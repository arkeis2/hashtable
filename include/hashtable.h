#define INIT_SIZE 64
#include <stdint.h>

struct cell {
  uint32_t key;
  void *value;
  struct cell *next;
};

struct hashtable{
  struct cell **cell_array;
};

struct cell *init_cell();
struct hashtable *init_map();
