#ifndef _options_h_
#define _options_h_

/**
 * Looks for option -letter=val in command-line arguments,
 * i.e. inside argv (size argc).
 *
 * @PARAM letter: option code (single character) to search for.
 *
 * @RETURN: NULL if option is absent from all argv[i], 1 <= i < argc,
 * or the address of the character after letter,
 * or the next one if it is '='.
 */
char *option_string( char letter, int argc, char *argv[] );

/**
 * Looks for integer option named letter in argv,
 * and if found stores its integer value in *p_val.
 * Example:
 *    if searching for option 'b' and user passed -b=5,
 *    then stores 5 in *p_val.
 *
 * @RETURN: 0 if option letter is found and has a valid integer value.
 * Errors:
 *    - p_val is NULL.
 *    - searched option is not found.
 *    - option has no valid integer value (e.g. -b=, -b=toto, or -b).
 */
int   option_int( char letter, int argc, char *argv[], int *p_val );

/**
 * Looks for option named letter in argv.
 *
 * @RETURN: 0 (false) if option letter is not found, 1 if found.
 */
int   option_flag( char letter, int argc, char *argv[] );

#endif
