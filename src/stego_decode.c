#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include <steg1ano/byte.h>
#include <steg1ano/contents.h>
#include <steg1ano/stego.h>

#define CANARY 0xefbeadde



int stego_decode_block( byte_t *ptr, size_t size, image_t img, int *p_row, int *p_col, int b ) {
  if (NULL == ptr || NULL == img || NULL == p_row || NULL == p_col) {
    fprintf(stderr, "ERROR stego_decode_block : paramètre invalide.\n");
    return -1;
  }

  if(!((b==1)||(b==2)||(b==4)||(b==8))){
    fprintf(stderr, "ERROR stego_decode_block: b must be 1, 2, 4, or 8.\n");
    return -1;
  }

  byte_t byteCache;
  int nb_pixel = 8/b;

  for(size_t oct=0; oct<size; oct++) {
    for(int i=0; i<nb_pixel; i++) {
      if (*p_row < 0 || *p_col < 0 || *p_row >= img->height || *p_col >= img->width) {
        fprintf(stderr, "ERROR stego_decode_block: not enough remaining pixels.\n");
        return -1;
      }

      byte_get_lsb(img->pix[*p_row][*p_col], b, &byteCache);
      byte_set_bits(ptr, i*b, b, byteCache);

      if(*p_col<img->width-1) {
        (*p_col)++;
      }
      else {
        (*p_row)++;
        *p_col = 0;
      }
    }
    ptr++;
  }
  return 0;

}

int stego_decode_analyse_canary( image_t img ) {
  char b_list[] = {1, 2, 4, 8};
  int row, col;
  unsigned int canary;
  byte_t *pcanary = (byte_t*)&canary;

  for(int i=0; i<4; i++) {
    pcanary = (byte_t*)&canary;
    row = 0, col = 0;
    if (0 != stego_decode_block(pcanary, 4, img, &row, &col, b_list[i])) {
      continue;
    }

    if(canary==CANARY) return b_list[i];
  }
  return -1;
}

int stego_decode( image_t img ) {
  if (NULL == img) {
    fprintf(stderr, "ERROR stego_decode: invalid image.\n");
    return -1;
  }

  int b = stego_decode_analyse_canary(img);
  if(-1==b) {
    fprintf(stderr, "ERROR stego_decode: no hidden message found in image.\n");
    return -1;
  }
  int row = 0, col = 0;

  stego_header_t stegoHeader;
  if(stego_decode_block((byte_t *)&stegoHeader, sizeof(stegoHeader), img, &row, &col, b)) return -1;
  if (0 == stegoHeader.name_len || 0 == stegoHeader.content_len) {
    fprintf(stderr, "ERROR stego_decode: invalid header.\n");
    return -1;
  }

  char *filename = calloc((size_t)stegoHeader.name_len, sizeof(char));
  if (NULL == filename) {
    return -1;
  }
  if(stego_decode_block((byte_t *)filename, stegoHeader.name_len, img, &row, &col, b)) {
    free(filename);
    return -1;
  }
  filename[stegoHeader.name_len - 1] = '\0';

  byte_t *contents = calloc((size_t)stegoHeader.content_len, sizeof(byte_t));
  if (NULL == contents) {
    free(filename);
    return -1;
  }
  if(stego_decode_block(contents, stegoHeader.content_len, img, &row, &col, b)) {
    free(filename);
    free(contents);
    return -1;
  }
 
  if(contents_write(filename, contents, stegoHeader.content_len)==-1) {
    fprintf(stderr, "ERROR stego_decode: cannot write output file %s.\n", filename);
    free(filename);
    free(contents);
    return -2;
  }

  free(filename);
  free(contents);

  return 0;
}
