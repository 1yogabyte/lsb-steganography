#include <stdlib.h>
#include <stdio.h>

#include <steg1ano/image.h>

image_t image_new( int height, int width, int nbchan ) {
  // TODO

  if (height < 0 || width < 0) {
    fprintf(stderr, "ERROR: height or width cannot be negative\n");
    return NULL;
  }

  if (nbchan != 1 && nbchan != 3) {
    fprintf(stderr, "ERROR: nbchan must be either 1 or 3\n");
    return NULL;
  }

  image_t image = malloc(sizeof(image_t));
  if (!image) {
    fprintf(stderr, "ERROR: Failed to allocate memory for image structure\n");
    return NULL;
  }
  image->height = height;
  image->width = width;
  image->nbchan = nbchan;
  image->pix = calloc(height,sizeof(*(image->pix)));
  if (!image->pix) {
    fprintf(stderr, "ERROR: Failed to allocate memory for pixel array\n");
    return NULL;
  }
  else{
    image-> pix[0] = calloc((height*width), sizeof(**(image->pix)));
    if (!image-> pix[0]) {
      fprintf(stderr, "ERROR: Failed to allocate memory for rows in pixel array\n");
      return NULL;
    }
    else{
      for(int i=1; i < height; i++){
        image->pix[i] = image->pix[0] + i*width;
      }
    }
  }
  return image;
}

int image_delete( image_t img ) {
  // TODO
  if(!img)
  {
    return -1;
  }
  free(img->pix[0]);
  free(img->pix);
  free(img);
  return 0;

}

int image_printf( image_t img ) {
  int  ret = 0;
  int  row;

  if ( NULL == img ) {
    fprintf( stderr, "ERROR image_new : *PAS* d'image ici!" );
    return -1;
  }

  ret += printf( "Image: %dx%dpx\n", img->width, img->height );

  for ( row = 0 ; row < img->height ; row++ ) {
    int col;
    for ( col = 0 ; col < img->width ; col++ ) {
      int chan;
      pixel_t v;
      for ( chan = 0 ; chan < img->nbchan-1 ; chan++ ) {
        image_get_pixel( img, row, col+chan, &v );
        ret += printf( "%03hhu.", v );
      }
      image_get_pixel( img, row, col+chan, &v );
      ret += printf( "%03hhu ", v );
    }
    ret += printf("\n");
  }

  return ret;
}

int image_get_height( image_t img ) {
  if ( NULL == img ) {
    return 0;
  }

  return img->height;
}

int image_get_width( image_t img ) {
  if ( NULL == img ) {
    return 0;
  }

  return img->width;
}

int image_get_nbchan( image_t img ) {
  if ( NULL == img ) {
    return 0;
  }

  return img->nbchan;
}

int image_get_pixel( image_t img, int r, int c, pixel_t * p_pix ) {
  // TODO

  if(!img){
    fprintf(stderr, "l'image est null");
    return -1;
  }
  if(r >= img->height || r < 0){
    fprintf(stderr, "Pixel hors dimension");
    return -1;
  }
  if(c >= img->width || c < 0 ){
    fprintf(stderr, "Pixel hors dimension");
    return -1;
  }
  *p_pix = img->pix[r][c];
  return 0;
}

int image_set_pixel( image_t img, int r, int c, pixel_t pix ) {
  // TODO
    if(!img){
    fprintf(stderr, "l'image est null");
    return -1;
  }
  if(r >= img->height || r < 0){
    fprintf(stderr, "Pixel hors dimension");
    return -1;
  }
  if(c >= img->width || c < 0 ){
    fprintf(stderr, "Pixel hors dimension");
    return -1;
  }
  img->pix[r][c] = pix;
  return 0;
}
