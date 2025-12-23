#define INIT_POW 6
#define INIT_SIZE (1 << INIT_POW)
#define PRIME 0x8032503B 
#include <stdint.h>

struct cell {
  void *value;
  size_t byte_size;
  struct cell *next;
  uint32_t hash;
};

struct hashtable{
  struct cell **cell_array;
  uint64_t size;
  uint64_t mask;
  uint64_t count;
};

struct cell *init_cell();
struct hashtable *init_set();

void resize(struct hashtable* set);

int add(struct hashtable *set, void *v, size_t byte_size);
int contains(struct hashtable *set, void *v, size_t byte_size);
void remove_value(struct hashtable *set, void *v, size_t byte_size);
void free_set(struct hashtable **set);
void print_set(struct hashtable *set);
