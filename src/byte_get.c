#include <stdio.h>
#include <assert.h>

#include <steg1ano/byte.h>



int byte_get_lsb( byte_t byte, unsigned int b, byte_t *p_lsb ) {
  byte_t mask;

  if(NULL == p_lsb) {
    fprintf( stderr, "ERROR - byte_get_lsb : p_lsb est null\n" );
    return -1;
  }

  if( b > 8 ) {
    fprintf( stderr, "ERROR - byte_get_lsb : b est supérieur à 8\n" );
    return -1;
  }

  mask =  0xFF >> (8 - b);
  *p_lsb = byte & mask;

  return 0;
}


int byte_get_bits( byte_t byte, unsigned int firstbit, unsigned int b, byte_t *p_res ) {
  byte_t mask;

  if( NULL == p_res ) {
    fprintf( stderr, "ERROR - byte_get_bits : p_res est null\n" );
    return -1;
  }

  if( firstbit + b > 8 ) {
    fprintf( stderr, "ERROR - byte_get_bits : bits sélectionnés invalides %d \n", firstbit + b );
    return -1;
  }

  mask =  0xFF >> (8 - b);
  mask = mask << firstbit;
  *p_res = (byte & mask) >> firstbit;

  return 0;
}
