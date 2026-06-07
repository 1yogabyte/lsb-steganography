#ifndef _byte_h_
#define _byte_h_

#include <stdlib.h>

typedef unsigned char byte_t;

//////
// Implementations are in:
//  src/byte_get.c, src/byte_set.c, and src/byte_print.c
//////

/**
 * PROVIDED FUNCTION
 * Helper function that can be useful for debugging:
 * prints all bytes of the memory block pointed to by ptr,
 * with size bytes.
 */
void print_octets(byte_t *ptr, size_t size) ; // provided


/**
 * Stores in *p_lsb
 * the b least significant bits of byte.
 * @RETURN: 0 on success.
 * Errors:
 *  - p_lsb == NULL
 *  - b > 8
 * Note: "lsb" means "least significant bit"
 */
int byte_get_lsb( byte_t byte, unsigned int b, byte_t *p_lsb );

/**
 * Modifies the b least significant bits of *p_byte
 * by replacing them with the b least significant bits of val.
 * @RETURN: 0 on success.
 * Errors:
 *  - p_byte == NULL
 *  - b > 8
 */
int byte_set_lsb( byte_t *p_byte, unsigned int b, byte_t val );


/**
 * Stores in *p_res
 * the bits from firstbit to firstbit+b of byte.
 *
 * Bit numbering:
 *   Bit 0 is the least significant bit.
 *   Bit 7 is the most significant bit.
 *
 * Examples:
 *   Suppose byte == 0x27,
 *   i.e. bits 00100111.
 *   - if firstbit==0 and b==8
 *     then *p_res is set to 0x27
 *   - if firstbit==0 and b==4
 *     then *p_res is set to 0x07
 *   - if firstbit==4 and b==4
 *     then *p_res is set to 0x02
 *   - if firstbit==2 and b==2
 *     then *p_res is set to 0x01
 *   - if firstbit==6 and b==2
 *     then *p_res is set to 0x00
 *   - if firstbit==0 and b==1
 *     then *p_res is set to 0x01
 *   - if firstbit==4 and b==1
 *     then *p_res is set to 0x00
 *
 * @RETURN: 0 on success.
 * Errors:
 *  - p_res == NULL
 *  - firstbit+b > 7
 */
int byte_get_bits( byte_t byte, unsigned int firstbit, unsigned int b, byte_t *p_res );


/**
 * Modifies bits from firstbit to firstbit+b in *p_byte
 * using the b least significant bits of val.
 *
 * Bit numbering:
 *   Bit 0 is the least significant bit.
 *   Bit 7 is the most significant bit.
 *
 * Examples:
 *   Suppose *p_byte == 0x27,
 *   i.e. bits 00100111,
 *   and val = 0x01.
 *   - if firstbit==0 and b==8
 *     then *p_byte becomes 0x01
 *   - if firstbit==0 and b==4
 *     then *p_byte is set to 0x21
 *   - if firstbit==4 and b==4
 *     then *p_byte is set to 0x17
 *   - if firstbit==2 and b==2
 *     then *p_byte is set to 0x2F
 *   - if firstbit==6 and b==2
 *     then *p_byte is set to 0xE7
 *   - if firstbit==1 and b==0
 *     then *p_byte is unchanged
 *   - if firstbit==1 and b==7
 *     then *p_byte is set to 0xA7
 *
 * @RETURN: 0 on success.
 * Errors:
 *  - p_byte == NULL
 *  - firstbit+b > 7
 */
int byte_set_bits( byte_t * p_byte, unsigned int firstbit, unsigned int b, byte_t val );




#endif
