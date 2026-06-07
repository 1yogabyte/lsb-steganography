#define _XOPEN_SOURCE 200809L
#include <unistd.h>

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include <steg1ano/pgm.h>


image_t test_pgm_read_with_comments( char * filename, int awaitedHeight, int awaitedWidth ) {
  image_t img;

  fprintf( stderr, "\e[36m** Testing function %s on image file %s\e[m\n", __func__+5, filename );

  fprintf( stderr, " \e[32m<= Check: Can read binary PGM image containing comments %s : \e[m\n", filename );
  img = pgm_read( filename );
  assert( NULL != img );
  assert( awaitedHeight == image_get_height( img ) );
  assert( awaitedWidth == image_get_width( img ) );
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );

  return img;
}

// checks that pixel (i, j) has expected value awaitedPixelValue
void assert_pixel_value( image_t img, int i, int j, int awaitedPixelValue ) {
  pixel_t pix;
  int ret;

  fprintf( stderr, " \e[32m<= Check: Pixel %d %d has expected value : \e[m\n", i, j);
  ret = image_get_pixel(img, i, j, &pix);

  assert( 0 ==  ret);
  assert( awaitedPixelValue ==  pix);
  fprintf( stderr, " \e[32m=> Check passed successfully\e[m\n" );
}


int main ( ) {
  image_t img = NULL;

  img =  test_pgm_read_with_comments( "image/pgm_test_lvl-3/lena_with_comments.pgm", 512, 512);
  // check that a few pixels have expected values
  assert_pixel_value( img, 0, 0, 162);
  assert_pixel_value( img, 42, 51, 162);
  assert_pixel_value( img, 55, 112, 120);

  exit( EXIT_SUCCESS );
}



