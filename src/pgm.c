#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#include <steg1ano/pgm.h>

void ignoreCom(FILE *fp) 
{
  int chara;
  char line[100];

  if (NULL == fp) {
    return;
  }

  while((chara = fgetc(fp))!=EOF && isspace(chara));

  if(chara=='#') 
  {
    fgets(line, sizeof(line), fp);
    ignoreCom(fp);
  }
  else if (chara != EOF) {
    fseek(fp, -1, SEEK_CUR);
  }
}

image_t pgm_read( char *filename ) {
  int height, width, nbchan = 1; 

  if (NULL == filename) {
    return NULL;
  }

  FILE *fp;
  fp = fopen(filename, "rb");
  if(NULL==fp) 
  {
    fprintf(stderr, "ERROR pgm_read: cannot open file %s.\n", filename);
    return (image_t)NULL;
  }

  char pgmType[3];
  if (1 != fscanf(fp, "%2s", pgmType)) {
    fclose(fp);
    return NULL;
  }
  if(strcmp(pgmType, "P5")) 
  {
    fprintf(stderr, "ERROR pgm_read: file %s is not a valid P5 PGM.\n", filename);
    fclose(fp);
    return (image_t)NULL;
  }
  
  ignoreCom(fp);
  if (1 != fscanf(fp, "%d", &width)) {
    fclose(fp);
    return NULL;
  }
  ignoreCom(fp);
  if (1 != fscanf(fp, "%d", &height)) {
    fclose(fp);
    return NULL;
  }

  ignoreCom(fp);
  int max_Value;
  if (1 != fscanf(fp, "%d", &max_Value)) {
    fclose(fp);
    return NULL;
  }
  if(255!=max_Value) 
  {
    fprintf(stderr, "ERROR pgm_read: file %s has invalid max value (expected 255).\n", filename);
    fclose(fp);
    return (image_t)NULL;
  }

  if (width <= 0 || height <= 0) {
    fclose(fp);
    return NULL;
  }

  fgetc(fp); /* consume header separator */

  image_t pimageNew = image_new(height, width, nbchan);
  if (NULL == pimageNew) {
    fclose(fp);
    return NULL;
  }

  for(int i=0; i<pimageNew->height; i++) 
  {
    for(int j=0; j<pimageNew->width; j++) 
    {
      if(!fread(&(pimageNew->pix[i][j]), sizeof(pimageNew->pix[0][0]), 1, fp)) 
      {
        fprintf(stderr, "ERROR pgm_read: missing pixel data in file %s.\n", filename);
        image_delete(pimageNew);
        fclose(fp);
        return (image_t)NULL;
      }
    }
  }
  fclose(fp);
  return pimageNew;
}



int pgm_write( char *filename, image_t img ) {
  int height, width;
  int ret = 0;
    
  if( NULL == img ) {
    return -1 ;
  }
  if( 1 != img->nbchan ) {
    return -2 ;
  }
  
  FILE *fp = fopen( filename, "wb" );
  if ( NULL == fp ) {
    fprintf( stderr, "ERROR pgm_write: cannot open %s: %s.\n", filename, strerror( errno ) );
    return -3;
  }
  ret += fprintf( fp, "P5\n" );
  
  ret   += fprintf( fp, "%d %d\n", img->width, img->height  );
  ret   += fprintf( fp, "%d\n", 255 );
  
  height = image_get_height( img );
  width  = image_get_width( img );
  
  ret = fwrite( img->pix[ 0 ], sizeof( img->pix[ 0 ][ 0 ] ), height * width, fp );
  if ( ret < width * height ) {
    fprintf( stderr, "ERROR pgm_write: cannot write pixel values: %s (%d/%d pixels written).\n", strerror( errno ), ret, width * height );
    fclose( fp );
    return -4;
  }
  
  fclose( fp );
  
  return ret;
}