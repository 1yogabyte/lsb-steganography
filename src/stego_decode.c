#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include <steg1ano/byte.h>
#include <steg1ano/contents.h>
#include <steg1ano/stego.h>

#define CANARY 0xefbeadde



int stego_decode_block( byte_t *ptr, size_t size, image_t img, int *p_row, int *p_col, int b ) {
  if(!((b==1)||(b==2)||(b==4)||(b==8))){
    fprintf(stderr, "ERROR decode, b != 1,2,4,8");
    return -1;
  }

  byte_t byteCache;
  int nb_pixel = 8/b;

  for(size_t oct=0; oct<size; oct++) {
    for(int i=0; i<nb_pixel; i++) {
      byte_get_lsb(img->pix[*p_row][*p_col], b, &byteCache);
      byte_set_bits(ptr, i*b, b, byteCache);

      if(*p_col>=img->width && *p_row>=img->height) {
        fprintf(stderr, "ERROR stego_decode_block : pas assez des pixels restants.\n");
        return -1;
      }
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
  // TODO
  char b_list[] = {1, 2, 4, 8};
  int row, col;
  unsigned int canary;
  byte_t *pcanary = (byte_t*)&canary;

  for(int i=0; i<4; i++) {
    pcanary = (byte_t*)&canary;
    row = 0, col = 0;
    stego_decode_block(pcanary, 4, img, &row, &col, b_list[i]);

    if(canary==CANARY) return b_list[i];
  }
  return -1;
}

int stego_decode( image_t img ) {
  // TODO
  int b = stego_decode_analyse_canary(img);
  if(-1==b) {
    fprintf(stderr, "ERROR stego_decode : aucun message n'est caché dans l'image.\n");
    return -1;
  }
  int row = 0, col = 0;

  stego_header_t stegoHeader;
  if(stego_decode_block((byte_t *)&stegoHeader, sizeof(stegoHeader), img, &row, &col, b)) return -1;

  char *filename = calloc(stegoHeader.name_len, sizeof(stegoHeader.name_len));
  if(stego_decode_block((byte_t *)filename, stegoHeader.name_len, img, &row, &col, b)) return -1;

  byte_t *contents = calloc(stegoHeader.content_len, sizeof(stegoHeader.content_len));
  if(stego_decode_block(contents, stegoHeader.content_len, img, &row, &col, b)) return -1;
 
  if(contents_write(filename, contents, stegoHeader.content_len)==-1) {
    fprintf(stderr, "ERROR stego_decode : le fichier %s ne peut pas être écrit.\n", filename);
    return -2;
  }

  free(filename);
  free(contents);

  return 0;
}
