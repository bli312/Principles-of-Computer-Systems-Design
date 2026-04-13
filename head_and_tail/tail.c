#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

// Function to determine if a file is likely binary
// Returns 1 if binary, 0 if likely text, -1 on error
int is_binary_file(const char *filepath) {
    FILE *file = fopen(filepath, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    unsigned char buf[8192];
    size_t bytesRead = fread(buf, 1, sizeof(buf), file);
    fclose(file);

    for (size_t i = 0; i < bytesRead; i++) {
        unsigned char c = buf[i];
        // check for non-text bytes
        if (!isprint(c) && c != '\t' && c != '\n' && c != '\r') {
            return 1; // binary
        }
    }

    return 0; // likely text
}

long int count_lines(const char *filename) {
    FILE *in;
    int ch;
    long int lines = 0;

    in = fopen(filename, "rb");

    if (in == NULL) {
        fprintf(stderr, "Unable to open the file %s for reading\n", filename);
        return EXIT_FAILURE;
    }

    int last_new = 1;

    while ((ch = fgetc(in)) != EOF) {
        if (ch == '\n') {
            lines++;
            last_new = 1;
        } else {
            last_new = 0;
        }
    }

    if (last_new == 0 && ftell(in) > 0) {
        lines++;
    }

    fclose(in);
    return lines;
}

int print_file(FILE *in) {
    char buff[8192];
    // while (fgets(buff, sizeof(buff), in) != NULL) {
    //     printf("%s", buff);
    // }
    size_t bytes;
    while ((bytes = fread(buff, 1, sizeof(buff), in)) > 0) {
        fwrite(buff, 1, bytes, stdout);
    }
    return 0;
}

// int main(int argc, char *argv[]) {

//     // check command line for correct number of arguments
//     if (argc != 3) {
//         fprintf(stderr, "Usage: %s <number of lines> <filename>\n", argv[0]);
//         return EXIT_FAILURE;
//     }

//     // Check if k is positive integer
//     char *endptr;
//     long int k = strtol(argv[1], &endptr, 10);
//     if (*endptr != '\0' || k < 0) {
//         fprintf(stderr, "invalid k\n");
//         return EXIT_FAILURE;
//     }

//     if (k == 0) {
//         return EXIT_SUCCESS;
//     }

//     // Check if file_name is valid
//     const char *file_name = argv[2];

//     FILE *file = fopen(file_name, "rb");
//     if (file == NULL) {
//         fprintf(stderr, "invalid file\n");
//         return EXIT_FAILURE;
//     }

//     if (is_binary_file(file_name)) {
//         print_file(file);
//         fclose(file);
//         return EXIT_SUCCESS;
//     }

//     long int num_lines = count_lines(file_name);

//     if (k >= num_lines) { // if k is greater, then print the entire file
//         print_file(file);
//         fclose(file);
//         return EXIT_SUCCESS;
//     }

//     if (num_lines == 0 || num_lines == 1) {
//         print_file(file);
//         fclose(file);
//         return EXIT_SUCCESS;
//     }

//     rewind(file);

//     char buff[8192];
//     long int count = 0;

//     while (fgets(buff, sizeof(buff), file) != NULL) {
//         // while ((bytes = fread(buff, 1, sizeof(buff), file)) > 0) {
//         count++;
//         if (count <= (num_lines - k)) {
//             // printf("I AM JUMPING IT\n");
//             continue;
//         }
//         // printf("%s", buff);
//         fwrite(buff, 1, strlen(buff), stdout);
//     }

//     // printf("\nnum of lines for this file: %ld\n", num_lines);
//     fclose(file);
//     return EXIT_SUCCESS;
// }

// int main(int argc, char *argv[]) {

//     // check command line for correct number of arguments
//     if (argc != 3) {
//         fprintf(stderr, "Usage: %s <number of lines> <filename>\n", argv[0]);
//         return EXIT_FAILURE;
//     }

//     // Check if k is positive integer
//     char *endptr;
//     long int k = strtol(argv[1], &endptr, 10);
//     if (*endptr != '\0' || k < 0) {
//         fprintf(stderr, "invalid k\n");
//         return EXIT_FAILURE;
//     }

//     if (k == 0){
//         return EXIT_SUCCESS;
//     }

//     const char *file_name = argv[2];
//     FILE *in = fopen(file_name, "r");
//     if (in == NULL) {
//         fprintf(stderr, "invalid file\n");
//         return EXIT_FAILURE;
//     };

//     return EXIT_SUCCESS;
// }

int main(int argc, char *argv[]) {

    // check command line for correct number of arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <number of lines> <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Check if k is positive integer
    char *endptr;
    long int k = strtol(argv[1], &endptr, 10);
    if (*endptr != '\0' || k < 0) {
        fprintf(stderr, "invalid k\n");
        return EXIT_FAILURE;
    }

    if (k == 0) {
        return EXIT_SUCCESS;
    }

    // Check if file_name is valid
    const char *file_name = argv[2];

    FILE *file = fopen(file_name, "rb");
    if (file == NULL) {
        fprintf(stderr, "invalid file\n");
        return EXIT_FAILURE;
    }

    long int num_lines = count_lines(file_name);

    if (k >= num_lines || num_lines <= 1) {
        print_file(file);
        fclose(file);
        return EXIT_SUCCESS;
    }

    long int skip = num_lines - k;
    rewind(file);

    char buf[8192];
    size_t bytes;
    long int current_lines = 0;

    while ((bytes = fread(buf, 1, sizeof(buf), file)) > 0) {
        for (size_t i = 0; i < bytes; i++) {
            unsigned char c = (unsigned char) buf[i];
            if (current_lines >= skip) {
                if (fwrite(&c, 1, 1, stdout) != 1) {
                    // write error
                    fclose(file);
                    return EXIT_FAILURE;
                }
            }

            if (c == '\n') {
                current_lines++;
            }
        }
    }

    // printf("HHAHAA\n");
    fclose(file);
    return EXIT_SUCCESS;
}
