#include <stdio.h>
#include <string.h>
#include <errno.h>


#include <steg1ano/contents.h>

byte_t *contents_read( char *filename, size_t *p_size ) {

  FILE *fp;

  if(NULL == p_size || NULL == filename){
    fprintf( stderr, "ERROR contents_read: invalid input pointers.\n");
    return NULL;
  }

  fp = fopen(filename, "rb");
  if (NULL == fp)
  {
    fprintf(stderr, "ERROR contents_read: cannot open %s: %s.\n", filename, strerror( errno ) );
    return NULL;
  }

  fseek(fp, 0, 2);
  size_t size = ftell(fp);
  fseek(fp, 0, 0);

  byte_t *contents = calloc(size, sizeof(byte_t));
  if (NULL == contents)
  {
    fprintf(stderr, "ERROR contents_read: failed to allocate memory for file content.\n");
    fclose(fp);
    return NULL;
  }

  size_t bytes_read = fread(contents, sizeof(byte_t), size, fp);
  if (bytes_read != size)
  {
    fprintf(stderr, "ERROR contents_read: failed while reading file content.\n");
    free(contents);
    fclose(fp);
    return NULL;
  }

  fclose(fp);
  *p_size = size; 
  return contents;
}


int contents_write( char *filename, byte_t *contents, size_t size ) {
  FILE *fp;

  if ( NULL == filename || NULL == contents || 0 == size ) {
    fprintf( stderr, "ERROR contents_write: nothing to write.\n" );
    return -1;
  }

  fp = fopen( filename, "wb" );
  if ( NULL == fp ) {
    fprintf( stderr, "ERROR contents_write: cannot open %s: %s.\n", filename, strerror( errno ) );
    return -1;
  }

  if ( fwrite( contents, sizeof( contents[0] ), size, fp ) < size ) {
    fprintf( stderr, "ERROR contents_write: cannot write %s: %s.\n", filename, strerror( errno ) );
    fclose( fp );
    return -1;
  }

  fclose( fp );

  return 0;
}
