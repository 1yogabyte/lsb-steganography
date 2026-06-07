#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#include <steg1ano/byte.h>
#include <steg1ano/contents.h>
#include <steg1ano/stego.h>

#define CANARY 0xefbeadde

int stego_encode_block( byte_t *ptr, size_t size, image_t img, int *p_row, int *p_col, int b ) {
  if (NULL == ptr || NULL == img || NULL == p_row || NULL == p_col) {
    fprintf(stderr, "ERROR stego_encode_block : paramètre invalide.\n");
    return -1;
  }

  if(!(b==1 || b==2 || b==4 || b==8)) {
    fprintf(stderr, "ERROR stego_encode_block: b must be 1, 2, 4, or 8.\n");
    return -1;
  }

  byte_t byteCache;
  int nb_pix = 8/b;

  for(size_t octet=0; octet<size; octet++) {
    for(int i=0; i<nb_pix; i++) {
      if (*p_row < 0 || *p_col < 0 || *p_row >= img->height || *p_col >= img->width) {
        fprintf(stderr, "ERROR stego_encode_block: not enough remaining pixels.\n");
        return -1;
      }

      byte_get_bits(*ptr, i*b, b, &byteCache);
      byte_set_lsb(&(img->pix[*p_row][*p_col]), b, byteCache);

      if(*p_col<img->width-1) 
      {
        (*p_col)++;
      }
      else 
      {
        (*p_row)++;
        *p_col = 0;
      }
    }
    ptr++;
  }
  return 0;
}

int stego_encode( image_t img, char *filename, int b ) {
  if (NULL == img || NULL == filename) {
    fprintf(stderr, "ERROR stego_encode : paramètre invalide.\n");
    return -1;
  }

  stego_header_t stegoHeader;
  size_t content_len = 0;
  byte_t *contents = NULL;
  size_t name_len = strlen(filename) + 1;

  if (name_len > UINT_MAX) {
    fprintf(stderr, "ERROR stego_encode: filename is too long.\n");
    return -1;
  }

  contents = contents_read(filename, &content_len);
  if (NULL == contents) {
    return -1;
  }

  if (content_len > UINT_MAX) {
    fprintf(stderr, "ERROR stego_encode: payload is too large.\n");
    free(contents);
    return -1;
  }

  stegoHeader.canary = CANARY;
  stegoHeader.name_len = (unsigned int)name_len;
  stegoHeader.content_len = (unsigned int)content_len;

  int row = 0, col = 0;

  if(stego_encode_block((byte_t *)&stegoHeader, sizeof(stegoHeader), img, &row, &col, b)) {
    fprintf(stderr, "ERROR stego_encode: header encoding failed.\n");
    free(contents);
    return -1;
  }
  if(stego_encode_block((byte_t *)filename, stegoHeader.name_len, img, &row, &col, b)) {
    fprintf(stderr, "ERROR stego_encode: filename encoding failed for %s.\n", filename);
    free(contents);
    return -1;
  }
  if(stego_encode_block(contents, stegoHeader.content_len, img, &row, &col, b)) {
    fprintf(stderr, "ERROR stego_encode: payload encoding failed for %s.\n", filename);
    free(contents);
    return -1;
  }

  free(contents);
  return 0;
}

