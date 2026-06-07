#ifndef _stego_h_
#define _stego_h_

#include <stdlib.h>

#include <steg1ano/byte.h>
#include <steg1ano/image.h>

typedef struct {
  unsigned int      canary; /* Marker indicating hidden data */
  unsigned int    name_len; /* Hidden filename length */
  unsigned int content_len; /* Hidden file size in bytes */
} stego_header_t;

//////
// Implementations are in src/stego_decode.c and src/stego_encode.c.
//////

/**
 * Decodes a hidden block of size bytes
 * from image img, starting at pixel (*p_row, *p_col),
 * and stores it in byte array ptr.
 * Updates *p_row and *p_col to the next available pixel
 * after the decoded block.
 * @PARAM ptr: output byte array where decoded block is stored.
 * @PARAM size: number of bytes to extract (size of ptr array).
 * @PARAM img: image that contains hidden data.
 * @PARAM p_row, p_col: row/column of the first pixel used for decoding;
 *                      updated by the function to the next pixel after decode.
 * @PARAM b: bit depth (number of least significant bits used per pixel).
 * @RETURN: 0 on success.
 * Errors:
 *  - not enough remaining pixels to recover size bytes.
 *  - b is not 1, 2, 4, or 8.
 */
int stego_decode_block( byte_t *ptr, size_t size, image_t img, int *p_row, int *p_col, int b );


/**
 * Encodes the byte block ptr (size bytes)
 * into image img, starting at pixel (*p_row, *p_col).
 * Updates *p_row and *p_col to the next available pixel
 * after the encoded block.
 * @PARAM ptr: byte array containing data to encode.
 * @PARAM size: number of bytes to encode (size of ptr array).
 * @PARAM img: image where hidden data is written.
 * @PARAM p_row, p_col: row/column of first pixel used for encoding;
 *                      updated by the function after encode.
 * @PARAM b: bit depth (number of least significant bits used per pixel).
 * @RETURN: 0 on success.
 * Errors:
 *  - not enough remaining pixels to hide size bytes.
 *  - b is not 1, 2, 4, or 8.
 */
int stego_encode_block( byte_t *ptr, size_t size, image_t img, int *p_row, int *p_col, int b );


/**
 * Encodes the contents of file filename into image img,
 * using bit depth b, through three blocks:
 *    encodes header (canary, filename length, file length),
 *    encodes filename,
 *    encodes file contents.
 *
 * @RETURN: 0 on success.
 * Errors:
 *    - filename is not readable.
 *    - not enough pixels in image to encode all three blocks.
 *    - b is not 1, 2, 4, or 8.
 */
int stego_encode( image_t img, char *filename, int b );

/**
 * Analyzes an image to detect the canary marker by testing all
 * possible values of b.
 *
 * @RETURN: b value that matches the canary, or -1 if not found.
 */
int stego_decode_analyse_canary( image_t img );

/**
 * Decodes hidden information from an image.
 *
 * Uses stego_decode_analyse_canary to determine the number
 * of bits used for hiding data.
 *
 * If decoding succeeds: prints the hidden filename,
 * and recreates the hidden file from extracted content.
 *
 * @RETURN: 0 if hidden data is found and file is recreated.
 * @RETURN: -1 if no hidden data is found in img.
 * @RETURN: -2 if the output file cannot be written.
 */
int stego_decode( image_t img );

#endif
