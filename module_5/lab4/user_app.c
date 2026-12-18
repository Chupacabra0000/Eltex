
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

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
        perror("Failed to open device");
        return EXIT_FAILURE;
    }

    printf("Connected to kernel module!\n\n");

    /* Read initial kernel message */
    bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes < 0) {
        perror("Read failed");
        close(fd);
        return EXIT_FAILURE;
    }

    buffer[bytes] = '\0';

    printf("Message from kernel: %s\n", buffer);

    /* Get message from command-line argument */
    const char *message = (argc > 1)
        ? argv[1]
        : "Hello from userspace!";

    /* Send message to kernel */
    bytes = write(fd, message, strlen(message));

    if (bytes < 0) {
        perror("Write failed");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("Sent to kernel: %s\n", message);
    printf("Bytes written: %zd\n\n", bytes);

    /* Read updated message */
    if (lseek(fd, 0, SEEK_SET) < 0) {
        perror("lseek failed");
        close(fd);
        return EXIT_FAILURE;
    }

    bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes < 0) {
        perror("Read failed");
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
