#ifndef _pgm_h_
#define _pgm_h_

#include <steg1ano/image.h>


/**
 * Loads a PGM image into memory
 * from file filename (PGM format).
 * @RETURN: image (allocated with image_new()), or NULL on error.
 * Errors:
 *  - filename cannot be read.
 *  - filename does not match grayscale PGM format.
 *  - invalid pointer arguments.
 */
image_t pgm_read( char *filename );

/**
 * PROVIDED FUNCTION
 * Writes image img to file filename in PGM format.
 * @RETURN: -1 on error; otherwise the number of written values.
 * Errors:
 *  - filename cannot be written.
 *  - img is NULL.
 */
int     pgm_write( char *filename, image_t img );

#endif
