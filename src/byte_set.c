#include <stdio.h>
#include <assert.h>

#include <steg1ano/byte.h>


int byte_set_lsb( byte_t *p_byte, unsigned int b, byte_t val ) {
  byte_t mask;

  if(NULL == p_byte) {
    fprintf( stderr, "ERROR - byte_set_lsb : p_byte est null\n" );
    return -1;
  }

  if( b > 8 ) {
    fprintf( stderr, "ERROR - byte_get_lsb : b est supérieur à 8\n" );
    return -1;
  }

  mask =  0xFF << b;
  *p_byte = (*p_byte & (mask)) | (val & (~mask));

  return 0;
}

int byte_set_bits( byte_t * p_byte, unsigned int firstbit, unsigned int b, byte_t val ) {
  // TODO

  byte_t mask;

  if( NULL == p_byte) {
    fprintf( stderr, "ERROR - byte_set_bits : p_byte est null\n" );
    return -1;
  }

  if( firstbit + b > 8 ) {
    fprintf( stderr, "ERROR - byte_set_bits : bits sélectionnés invalides %d \n", firstbit + b );
    return -1;
  }

  mask = 0xFF >> (8-b);
  mask = mask << firstbit;
  *p_byte = (*p_byte & (~mask)) | ((val & (mask >> firstbit)) << firstbit);
  return 0;
}
