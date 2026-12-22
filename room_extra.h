#include <stdio.h>

void CS_read_file(FILE* file, int* output_arr, int arr_size);

void CS_read_file(FILE* file, int* output_arr, int arr_size) {
    int buffer_idx = 0;
    int tile_idx   = 0;

    char buffer[4];
    int c;
    while ((c = fgetc(file)) != EOF && tile_idx < arr_size) {
        if (buffer_idx >= (sizeof(buffer) / sizeof(buffer[0])) - 1) {
            printf("Do you really need a tileset with over 999 tiles man\n");
            exit(1);
        }

        if (isspace((char)c)) continue;
        if ((char)c == CS_ROOM_SEPERATOR) {
            if (tile_idx > arr_size) {
                printf("woah pal\n");
                exit(1);
            }

            buffer[buffer_idx] = 0;

            output_arr[tile_idx] = atoi(buffer);
            tile_idx++;

            memset(buffer, 0, sizeof(buffer));
            buffer_idx = 0;

            continue;
        }

        buffer[buffer_idx] = c;
        buffer_idx++;
    }
}


