#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "hashtable.h"

int main(){
  int ret;
  struct hashtable *m = init_set();
  add(m, "farya", 5);
  assert(m->count == 1 && "Failed to add new key");
  assert(contains(m, "farya", 5) == 1 && "Key 'farya' should be present after addition");
  ret = add(m, "farya", 5);
  assert(ret == -1 && "Duplicate key should not increase count");

  // this should not be accepted
  ret = add(m, NULL, 0);
  assert(ret == -1 && "Adding NULL key should fail");
  ret = add(NULL, "test", 4);
  assert(ret == -1 && "Adding to NULL hashtable should fail");

  assert(contains(m, "farya", 5) == 1 && "Key 'farya' should be present");
  assert(contains(m, "fary", 4) == 0 && "Key 'fary' should not be present");

  assert(contains(m, "faryaa", 6) == 0 && "Key 'faryaa' should not be present");

  assert(contains(m, "farya", 4) == 0 && "Key 'fary' should not be present with smaller lenght");
  assert(contains(m, "farya", 6) == 0 && "Key 'fary' should not be present with larger lenght");

  // adding a few values
  add(m, "bob", 3);
  add(m, "charlie", 7);
  add(m, "alice", 5);
  assert((contains(m, "alice", 5) == 1) && "Key 'alice' should be present");
  assert((contains(m, "bob", 3) == 1) && "Key 'bob' should be present");
  assert((contains(m, "charlie", 7) == 1) && "Key 'charlie' should be present");

  // removing value (unique in its cell linked list)
  remove_value(m, "farya", 5);
  assert(contains(m, "farya", 5) == 0 && "Failed to remove key 'farya'");

  remove_value(m, "alice", 3);
  remove_value(m, "alice", 13);
  assert(contains(m, "alice", 5) == 1 && "removing with different length should not remove key");


  // testing resizing
  for (size_t i = 0; i < 1000; i++) {
    char *key = malloc(10);
    snprintf(key, 10, "key%d", (int)i);
    add(m, key, strlen(key));
    free(key);
  }

  // verify all elements are present
  for (size_t i = 0; i < 1000; i++) {
    char key[10];
    snprintf(key, 10, "key%d", (int)i);
    // assert((char *)m->cell_array[60]->value == key);
    assert(contains(m, key, strlen(key)) == 1 && "All added keys should be present after resizing");
  }

  //deleting head of a linked list
  remove_value(m, "key491", 6);
  assert(contains(m, "key491", 6) == 0 && "Failed to remove key 'key491'");

  // deleting in the middle of a linked list
  remove_value(m, "key106", 6);
  assert(contains(m, "key106", 6) == 0 && "Failed to remove key 'key106'");

  // deleting tail of a linked list
  remove_value(m, "key609", 6);
  assert(contains(m, "key609", 6) == 0 && "Failed to remove key 'key609'");

  // check that nothing else was deleted
  for (size_t i = 0; i < 1000; i++) {
    if (i == 491 || i == 106 || i == 609) continue;
    char key[10];
    snprintf(key, 10, "key%d", (int)i);
    assert(contains(m, key, strlen(key)) == 1 && "Other keys should remain after deletions");
  }

  free_set(&m);

  m = init_set();
  // stress test

  for (size_t i = 0; i < 100000000; i++) {
    char *key = malloc(15);
    snprintf(key, 15, "%d", (int)i);
    add(m, key, strlen(key));
    free(key);
  }


  for (size_t i = 0; i < 100000000; i++) {
    char key[15];
    snprintf(key, 15, "%d", (int)i);
    // assert((char *)m->cell_array[60]->value == key);
    // print_set(m);
    assert(contains(m, key, strlen(key)) == 1 && "All added keys should be present after resizing");
  }

  free_set(&m);

  printf("All tests passed\n");

  return 0;
}
