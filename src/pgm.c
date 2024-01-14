#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <ctype.h>

#include <steg1ano/pgm.h>

void ignoreCom(FILE *fp) 
{
  int chara;
  char line[100];

  while((chara = fgetc(fp))!=EOF && isspace(chara));

  if(chara=='#') 
  {
    fgets(line, sizeof(line), fp);
    ignoreCom(fp);
  }
  else fseek(fp, -1, 1);
}

image_t pgm_read( char *filename ) {
  int height, width, nbchan = 1; 

  FILE *fp;
  fp = fopen(filename, "rb");
  if(NULL==fp) 
  {
    fprintf(stderr, "ERROR pgm_read : impossible d'ouvrir le fichier %s. \n", filename);
    return (image_t)NULL;
  }

  char pgmType[3];
  fscanf(fp, "%s", pgmType);
  if(strcmp(pgmType, "P5")) 
  {
    fprintf(stderr, "ERROR pgm_read : le fichier %s respecte pas la forme PGM (P5).\n", filename);
    return (image_t)NULL;
  }
  
  ignoreCom(fp);
  fscanf(fp, "%d", &width);
  fscanf(fp, "%d", &height);
  fseek(fp, 1, 1);

  ignoreCom(fp);
  int max_Value;
  fscanf(fp, "%d", &max_Value);
  if(255!=max_Value) 
  {
    fprintf(stderr, "ERROR pgm_read : le fichier %s respecte pas la forme PGM (255).\n", filename);
    return (image_t)NULL;
  }
  fseek(fp, 1, SEEK_CUR);
  ignoreCom(fp);

  image_t pimageNew = image_new(height, width, nbchan);
  for(int i=0; i<pimageNew->height; i++) 
  {
    for(int j=0; j<pimageNew->width; j++) 
    {
      if(!fread(&(pimageNew->pix[i][j]), sizeof(pimageNew->pix[0][0]), 1, fp)) 
      {
        fprintf(stderr, "ERROR pgm_read : il manque des pixels dans le fichier %s.\n", filename);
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
  
  FILE *fp = fopen( filename, "w" );
  if ( NULL == fp ) {
    fprintf( stderr, "ERROR pgm_write : Impossible d'ouvrir %s: %s.\n", filename, strerror( errno ) );
    return -3;
  }
  ret += fprintf( fp, "P5\n" );
  
  ret   += fprintf( fp, "%d %d\n", img->width, img->height  );
  ret   += fprintf( fp, "%d\n", 255 );
  
  height = image_get_height( img );
  width  = image_get_width( img );
  
  ret = fwrite( img->pix[ 0 ], sizeof( img->pix[ 0 ][ 0 ] ), height * width, fp );
  if ( ret < width * height ) {
    fprintf( stderr, "ERROR pgm_write : Impossible d'écrire les valeurs des pixels: %s (%d/%d pixels écrits).\n", strerror( errno ), ret, width * height );
    fclose( fp );
    return -4;
  }
  
  fclose( fp );
  
  return ret;
}