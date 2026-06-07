#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include <steg1ano/byte.h>


void test_byte_get_lsb( void ) {
  byte_t val = 0;

  fprintf( stderr, "\e[36m** Testing function %s\e[m\n", __func__+5 );

  fprintf( stderr, " \e[32m<= Check: Can read byte LSBs :\e[m\n" );
  assert( 0 == byte_get_lsb( 0xAC, 4, &val ) );
  assert( 0x0C == val );
  assert( 0 == byte_get_lsb( 0xAB, 4, &val ) );
  assert( 0x0B == val );
  assert( 0 == byte_get_lsb( 0xFA, 2, &val ) );
  assert( 0x02 == val );
  assert( 0 == byte_get_lsb( 0xFE, 1, &val ) );
  assert( 0x00 == val );
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Reading more than 8 bits is correctly detected as an error :\e[m\n" );
  assert( 0 != byte_get_lsb( 0xaa, 9, &val ) );
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Passing NULL as third parameter is correctly detected as an error :\e[m\n" );
  assert( 0 != byte_get_lsb( 0xaa, 2, NULL ) );
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );
}

void test_byte_get_bits( void ) {
  byte_t extracted_bits = 0x00;

  fprintf( stderr, "\e[36m** Testing function %s\e[m\n", __func__+5 );

  fprintf( stderr, " \e[32m<= Check: Can extract a bit series from a byte :\e[m\n" );
  assert( 0 == byte_get_bits( 0xE1, 0, 1, &extracted_bits ) );
  assert( 0x01 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 4, 1, &extracted_bits ) );
  assert( 0x00 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 7, 1, &extracted_bits ) );
  assert( 0x01 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 0, 2, &extracted_bits ) );
  assert( 0x01 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 2, 2, &extracted_bits ) );
  assert( 0x00 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 4, 2, &extracted_bits ) );
  assert( 0x02 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 6, 2, &extracted_bits ) );
  assert( 0x03 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 0, 4, &extracted_bits ) );
  assert( 0x01 == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 4, 4, &extracted_bits ) );
  assert( 0x0E == extracted_bits );

  assert( 0 == byte_get_bits( 0xE1, 0, 8, &extracted_bits ) );
  assert( 0xE1 == extracted_bits );
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Trying to extract more than 8 bits is correctly treated as an error :\e[m\n" );
  assert( 0 != byte_get_bits( 0xA8, 5, 4, &extracted_bits ) );
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Passing NULL as last parameter is correctly detected as an error :\e[m\n" );
  assert( 0 != byte_get_bits( 0xA8, 0, 1, NULL ) );
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );
}



int main ( ) {
  test_byte_get_lsb();
  test_byte_get_bits();

  exit( EXIT_SUCCESS );
}



