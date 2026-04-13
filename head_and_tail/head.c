#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

    int fd = open(file_name, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "invalid file\n");
        return EXIT_FAILURE;
    }

    // 16Kbytes, malloc the space

    // 512bytes
    const size_t buffer_size = 512;
    char *buffer = malloc(buffer_size);
    if (buffer == NULL) {
        fprintf(stderr, "%s: unable to allocate %zu byte buffering\n", file_name, buffer_size);
        close(fd);
        return EXIT_FAILURE;
    }

    ssize_t bytes_read = 0;
    long num_lines = 0;

    // Read NBYTES into BUF from FD. Return the
    // number read, -1 for errors or 0 for EOF.

    // This function is a cancellation point and therefore not marked with
    // __THROW.

    while ((bytes_read = read(fd, buffer, buffer_size)) > 0) {
        ssize_t start = 0;
        for (ssize_t i = 0; i < bytes_read; i++) {
            // if (write(STDOUT_FILENO, &buffer[i], 1) == -1) {
            //     perror("write");
            //     // if (close(fd) == -1){
            //     //     fprintf(stderr, "%s: close error: %s\n", file_name, strerror(errno));
            //     //     free(buffer);
            //     //     return EXIT_FAILURE;
            //     // }
            //     free(buffer)
            //     close(fd);
            //     return EXIT_FAILURE;
            // }

            // if (buffer[i] == '\n') {
            //     num_lines++;
            //     if (num_lines >= k) {
            //         free(buffer);
            //         close(fd);
            //         return EXIT_SUCCESS;
            //     }
            // }

            if (buffer[i] == '\n') {
                ssize_t line_len = i - start + 1;
                ssize_t written = 0;
                while (written < line_len) {
                    ssize_t w = write(STDOUT_FILENO, buffer + start + written, line_len - written);
                    if (w == -1) {
                        perror("write");
                        free(buffer);
                        close(fd);
                        return EXIT_FAILURE;
                    }
                    written += w;
                }

                num_lines++;
                if (num_lines >= k) {
                    free(buffer);
                    close(fd);
                    return EXIT_SUCCESS;
                }
                start = i + 1;
            }
        }

        // if (start < bytes_read) {
        //     memmove(buffer, buffer + start, bytes_read - start);
        //     bytes_read -= start;
        //     start = 0;
        // } else {
        //     bytes_read = 0;
        //     start = 0;
        // }

        if (num_lines < k && start < bytes_read) {
            ssize_t remaining = bytes_read - start;
            ssize_t written = 0;
            while (written < remaining) {
                ssize_t w = write(STDOUT_FILENO, buffer + start + written, remaining - written);
                if (w == -1) {
                    perror("write");
                    free(buffer);
                    close(fd);
                    return EXIT_FAILURE;
                }
                written += w;
            }
        }
    }

    if (bytes_read == -1) {
        fprintf(stderr, "%s: read error: %s\n", file_name, strerror(errno));
        free(buffer);
        close(fd);
        return 0;
    }

    if (close(fd) == -1) {
        fprintf(stderr, "%s: close error: %s\n", file_name, strerror(errno));
        free(buffer);
        return EXIT_FAILURE;
    }

    free(buffer);
    return EXIT_SUCCESS;
}
