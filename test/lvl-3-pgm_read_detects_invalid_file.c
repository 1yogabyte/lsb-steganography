#define _XOPEN_SOURCE 200809L
#include <unistd.h>

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include <steg1ano/pgm.h>


void test_pgm_read_detects_invalid_pgm_files() {
  image_t img;

  fprintf( stderr, "\e[36m** Testing that test_pgm_read detects invalid PGM files \e[m\n");

  fprintf( stderr, " \e[32m<= Check: Reading a non-existent PGM file is correctly treated as an error : \e[m\n" );
  img = pgm_read( "image/pgm_test_lvl-3/file_that_does_not_exist.pgm" );
  assert( NULL == img);
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Reading a PGM file missing P5 is correctly treated as an error : \e[m\n" );
  img = pgm_read( "image/pgm_test_lvl-3/erreur_invalid_pgm_header_P5.pgm" );
  assert( NULL == img);
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Reading a PGM file missing row count is correctly treated as an error : \e[m\n" );
  img = pgm_read( "image/pgm_test_lvl-3/erreur_missing_number_line.pgm" );
  assert( NULL == img);
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Reading a PGM file without 3 textual integers is correctly treated as an error : \e[m\n" );
  img = pgm_read( "image/pgm_test_lvl-3/erreur_not_txt_integers.pgm" );
  assert( NULL == img);
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  fprintf( stderr, " \e[32m<= Check: Reading a PGM file with missing pixels is correctly treated as an error : \e[m\n" );
  img = pgm_read( "image/pgm_test_lvl-3/erreur_not_enough_pixels.pgm" );
  assert( NULL == img);
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );
}

int main ( ) {
  test_pgm_read_detects_invalid_pgm_files();

  exit( EXIT_SUCCESS );
}



