
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define DEVICE_PATH "/dev/simple_char"
#define BUFFER_SIZE 256

int main(int argc, char *argv[])
{
    int fd;
    char buffer[BUFFER_SIZE];
    ssize_t bytes;

    /* Open character device */
    fd = open(DEVICE_PATH, O_RDWR);

    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    printf("Connected to kernel module!\n\n");

    /* Read initial message from kernel */
    bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes < 0) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    buffer[bytes] = '\0';

    printf("Message from kernel: %s\n", buffer);

    /* Prepare userspace message */
    const char *message = (argc > 1)
        ? argv[1]
        : "Hello from userspace!";

    /* Write message to kernel */
    bytes = write(fd, message, strlen(message));

    if (bytes < 0) {
        perror("write");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("Sent to kernel: %s\n", message);
    printf("Bytes written: %zd\n\n", bytes);

    /*
     * device_write() resets the file offset to zero.
     * Therefore, lseek() is not required.
     */

    /* Read updated message from kernel */
    bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes < 0) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    buffer[bytes] = '\0';

    printf("Updated message from kernel: %s\n", buffer);

    /* Close device */
    close(fd);

    printf("\nDisconnected from kernel module.\n");

    return EXIT_SUCCESS;
}
