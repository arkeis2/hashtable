/* Implements a hash function.
 * Interface :
 *  in: pointer to a char array
 *      int: size of array
 *      (int: prime number for multiplication)
 *  out: 32 bits key */

uint32_t hash(char* value, uint32_t len, int prime);
  /* hashage par pilage:
   * multiplies key by constant (important) prime number
   * before adding next char (considered as a 8b int)
   */
