#include <stdio.h>
#include "camera.h"
#include "photo.h"

int main(void) {
    unsigned char photo[MAX_PHOTO_SIZE];
    unsigned char packed[PACKED_PHOTO_SIZE];
    unsigned char encoded[ENCODED_PHOTO_SIZE];
    int rows = 0;
    int cols = 0;

    while (1) {
        int size = get_next_photo(photo, &rows, &cols);
        
        if (size == 0) {
            break;
        }

        // Validate input
        if (rows <= 0 || cols <= 0 || rows * cols != size) {
            printf("Error: camera returned invalid dimensions (rows=%d, cols=%d, size=%d)\n", rows, cols, size);
            continue;
        }
        // --- 1. Print ASCII version ---
        int return_code = print_ascii(photo, rows, cols);
        if (return_code != ERR_OK) {
            printf("print_ascii error: %d\n", return_code);
            continue;
        }
        int ascii_size = rows * cols;


        // --- 2. Pack bits ---
        int packed_size = pack_bits(packed, photo, rows * cols);
        if (packed_size < 0) {
            printf("pack_bits error: %d\n", packed_size);
            continue;
        }

        // --- 3. Print packed version ---
        return_code = print_packed_bits(packed, rows, cols);
        if (return_code != ERR_OK) {
            printf("print_packed_bits error: %d\n", return_code);
            continue;
        }

        
        // --- 4. RLE Encode ---
        int rle_size = rle_encode(encoded, packed, rows, cols);
        if (rle_size < 0) {
            printf("rle_encode error: %d\n", rle_size);
            continue;
        }
        
        // --- 5. Print RLE version ---
        return_code = print_rle(encoded);
        if (return_code != ERR_OK) {
            printf("print_rle error: %d\n", return_code);
            continue;
        }

        // --- 6. Print summary line ---
        printf("\nASCII = %d bytes | Packed = %d bytes | RLE = %d bytes\n",
               ascii_size, packed_size, rle_size);
        printf("\n");
        
    }
    
    return 0;
}