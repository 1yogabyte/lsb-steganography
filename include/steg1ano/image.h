#ifndef _image_h_
#define _image_h_

typedef unsigned char pixel_t;

typedef struct {
  int      height; /* Number of rows    : M */
  int       width; /* Number of columns : N */
  int      nbchan; /* Number of color channels */
  pixel_t   **pix; /* Array of pixel rows */
} *image_t;


/**
 * Allocates an image of size width*height pixels
 * with nbchan color channels
 * and initializes all pixels to zero.
 *
 * The 2D pixel array must be contiguous in memory.
 *
 * @RETURN: image address in memory, or NULL on error.
 * Errors:
 *   - height or width is < 0.
 *   - nbchan is different from 1 or 3.
 */
image_t  image_new( int height, int width, int nbchan );

/**
 * Frees an image previously allocated with image_new().
 * @RETURN: 0 on success.
 * Errors: if img is NULL.
 */
int     image_delete( image_t img );


/**
 * Prints image img to stdout.
 * @RETURN a negative number if img == NULL, >= 0 otherwise.
 */
int      image_printf( image_t img ); // provided

/**
 * Returns image height (number of rows),
 * or 0 if img is NULL.
 */
int      image_get_height( image_t img );

/**
 * Returns image width (number of columns),
 * or 0 if img is NULL.
 */
int      image_get_width( image_t img );

/**
 * Returns the number of color channels in image img,
 * or 0 if img is NULL.
 */
int      image_get_nb_chan( image_t img );

/**
 * Stores in *p_pix the pixel at row r and column c from image img.
 * img must be a grayscale image.
 * @RETURN: 0 on success, -1 on error.
 * Errors:
 *  - r or c is out of image bounds.
 *  - img is NULL.
 */
int      image_get_pixel( image_t img, int r, int c, pixel_t *p_pix );

/**
 * Sets the pixel at row r and column c in image img to value pixel.
 * img must be a grayscale image.
 * @RETURN: 0 on success, -1 on error.
 * Errors:
 *  - r or c is out of image bounds.
 *  - img is NULL.
 */
int      image_set_pixel( image_t img, int r, int c, pixel_t pix );

#endif
