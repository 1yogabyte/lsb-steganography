#ifndef _contents_h_
#define _contents_h_

#include <stdlib.h>

#include <steg1ano/byte.h>

/*
 * Loads into memory the contents of file filename
 * into a dynamically allocated byte array,
 * and stores the file size (i.e. byte array size) in *p_size.
 *
 * The file is treated as binary
 * (bytes are read exactly as-is), even if it contains
 * ASCII text.
 *
 * The returned byte array is dynamically allocated.
 * It must later be freed with free(3).
 *
 * @RETURN: address of the byte array read from the file,
 *          or NULL on error.
 * Errors:
 *    - filename cannot be read.
 *    - p_size is NULL.
 */
byte_t *contents_read( char *filename, size_t * p_size );


/*
 * Writes the byte array contents of length size
 * into file filename.
 *
 * The file is treated as binary
 * (bytes are written exactly as-is), even if it contains
 * ASCII text.
 *
 * @RETURN: 0 on success.
 *
 * Errors:
 *    - filename cannot be opened for writing,
 *      or a write error occurs.
 */
int     contents_write( char *filename, byte_t *contents, size_t size );

#endif
