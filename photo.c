#include <stdio.h>
#include "camera.h"
#include "photo.h"


/*
 * Function: print_ascii
 * ---------------------
 * Displays a binary photo as ASCII art using '*' for black pixels ('1')
 * and '.' for white pixels ('0').
 *
 * Parameters:
 *   photo[] - The binary photo array ('0' and '1' characters)
 *   rows    - Number of rows in the photo
 *   cols    - Number of columns in the photo
 *
 * Returns:
 *   ERR_OK if successful,
 *   ERR_INVALID_PHOTO_SIZE if input size is invalid,
 *   ERR_UNKNOWN_CHARACTER if an unexpected character is found.
 *
 * Notes:
 *   Prints the image directly to standard output.
 */
int print_ascii(const unsigned char photo[], int rows, int cols) {
    // Validate input
    if (rows <= 0 || cols <= 0 || rows * cols > MAX_PHOTO_SIZE) {
        return ERR_INVALID_PHOTO_SIZE;
    }

    for (int i = 0; i < rows * cols; i++) {
        unsigned char ch = photo[i];

        if (ch == '1') {
            // putchar() prints a single character to the terminal.
            // Source: https://www.tutorialspoint.com/c_standard_library/c_function_putchar.htm 
            putchar('*');
        } else if (ch == '0') {
            putchar('.');
        } else {
            return ERR_UNKNOWN_CHARACTER;
        }

        // Move to next line at the end of each row
        if ((i + 1) % cols == 0) {
            putchar('\n');
        }
    }

    return ERR_OK;
}


/*
 * Function: pack_bits
 * -------------------
 * Converts a binary image array ('0' and '1') into a packed bit format.
 * Each byte in the output contains 8 pixels, with the most significant bit first.
 *
 * Parameters:
 *   packed[]  - Output array to store packed bits
 *   photo[]   - Input binary photo array ('0' and '1')
 *   num_chars - Total number of characters (pixels) in the photo
 *
 * Returns:
 *   The number of bytes stored in packed[],
 *   or an error code if input is invalid or contains unknown characters.
 */
int pack_bits(unsigned char packed[], const unsigned char photo[], int num_chars) {
    // Validate input
    if (num_chars <= 0 || num_chars > MAX_PHOTO_SIZE) {
        return ERR_INVALID_PHOTO_SIZE;
    }

    int packed_index = 0;
    unsigned char current_byte = 0;

    for (int i = 0; i < num_chars; i++) {
        unsigned char ch = photo[i];

        if (ch != '0' && ch != '1') {
            return ERR_UNKNOWN_CHARACTER;
        }

        int bit_position = 7 - (i % 8);  // most-significant bit first
        if (ch == '1') {
            current_byte = current_byte | (1 << bit_position);
        }

        // Once a byte is filled, store it to packed array
        if ((i % 8) == 7) {
            packed[packed_index++] = current_byte;
            current_byte = 0;
        }
    }

    // If total bits is not a multiple of 8, store remaining bits to packed array
    if (num_chars % 8 != 0) {
        packed[packed_index++] = current_byte;
    }

    return packed_index;
}


/*
 * Function: print_packed_bits
 * ---------------------------
 * Displays a packed-bit image using '+' for 1s and '-' for 0s.
 * Reads bits from most-significant to least-significant in each byte.
 *
 * Parameters:
 *   packed[] - The packed bit array
 *   rows     - Number of rows in the original photo
 *   cols     - Number of columns in the original photo
 *
 * Returns:
 *   ERR_OK if successful,
 *   ERR_INVALID_PHOTO_SIZE if input is invalid.
 *
 * Notes:
 *   Prints the image directly to standard output.
 */
int print_packed_bits(const unsigned char packed[], int rows, int cols) {
    // Validate input
    if (rows <= 0 || cols <= 0) {
        return ERR_INVALID_PHOTO_SIZE;
    }

    for (int i = 0; i < rows * cols; i++) {
        unsigned char byte = packed[i / 8];
        int bit_position = 7 - (i % 8);
        int bit_value = (byte >> bit_position) & 1;
        
        if (bit_value == 1) {
            putchar('+');
        } else if (bit_value == 0) {
            putchar('-');
        } else {
            return ERR_UNKNOWN_CHARACTER;
        }
        
        if ((i + 1) % cols == 0) {
            putchar('\n');
        }
    }
    
    return ERR_OK;
}


/*
 * Function: rle_encode
 * --------------------
 * Encodes a packed-bit image using Run-Length Encoding (RLE).
 * The encoded format starts with two bytes (rows, cols) followed by alternating
 * run lengths of black and white pixel segments.
 *
 * Parameters:
 *   encoded_result[] - Output array to store encoded data
 *   packed[]         - Input packed-bit image
 *   rows, cols       - Dimensions of the image
 *
 * Returns:
 *   The number of bytes written to encoded_result[],
 *   or ERR_INVALID_PHOTO_SIZE if dimensions are invalid.
 *
 * Notes:
 *   The first run always represents black pixels (bit = 1).
 */
int rle_encode(unsigned char encoded_result[], const unsigned char packed[], int rows, int cols) {
    // Validate input
    if (rows <= 0 || cols <= 0 || rows > 255 || cols > 255) {
        return ERR_INVALID_PHOTO_SIZE;
    }

    int encoded_index = 0;
    
    // Store rows and columns
    encoded_result[encoded_index++] = rows;
    encoded_result[encoded_index++] = cols;
    
    // Start with black pixels
    int current_bit = 1;

    int run_length = 0;

    for (int i = 0; i < rows * cols; i++) {
        int byte_index = i / 8;
        int bit_index = 7 - (i % 8);
        int bit = (packed[byte_index] >> bit_index) & 1;

        if (bit == current_bit) {
            run_length++;
            // If run is > 254
            if (run_length == 255) {
                encoded_result[encoded_index++] = run_length;
                encoded_result[encoded_index++] = 0; // so the encoder keeps the bit color the same for runs > 254
                run_length = 0;
            }
        } else {
            encoded_result[encoded_index++] = run_length;
            run_length = 1;
            current_bit = bit;
        }
    }

    encoded_result[encoded_index++] = run_length;

    return encoded_index;

}


/*
 * Function: print_rle
 * -------------------
 * Decodes and prints an RLE-encoded image using '#' for black pixels and spaces for white.
 *
 * Parameters:
 *   encoded[] - The RLE-encoded data array
 *
 * Returns:
 *   ERR_OK if successful,
 *   ERR_INVALID_PHOTO_SIZE if rows/cols are invalid,
 *   ERR_UNKNOWN_CHARACTER if unexpected data occurs.
 *
 * Notes:
 *   The first two bytes of encoded[] store rows and columns.
 *   Alternates between black and white runs for each length value.
 */
int print_rle(const unsigned char encoded[]) {
    int rows = encoded[0];
    int cols = encoded[1];

    // Validate input
    if (rows <= 0 || cols <= 0) {
        return ERR_INVALID_PHOTO_SIZE;
    }

    int current_bit = 1; // Start with black pixels
    int pixel_count = 0;
    int col_position = 0;
    int index = 2;

    while (pixel_count < rows * cols) {
        int run_length = encoded[index++];

        for (int i = 0; i < run_length && pixel_count < rows * cols; i++) {
            if (current_bit == 1) {
                putchar('#');
            } else if (current_bit == 0) {
                putchar(' ');
            } else {
                return ERR_UNKNOWN_CHARACTER;
            }
            pixel_count++;
            col_position++;

            // Move to next row
            if (col_position == cols) {
                putchar('\n');
                col_position = 0;
            }
        }

        // Alternate between black and white runs
        current_bit = !current_bit;
    }

    return ERR_OK;
}
