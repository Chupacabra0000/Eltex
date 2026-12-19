
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#include <sys/socket.h>
#include <linux/netlink.h>

#define NETLINK_USER 31
#define MAX_PAYLOAD 1024

int main(void)
{
    int sock_fd;
    int result;

    struct sockaddr_nl src_addr;
    struct sockaddr_nl dest_addr;

    struct nlmsghdr *nlh;
    struct iovec iov;
    struct msghdr msg;

    char input[MAX_PAYLOAD];

    /* Create Netlink socket */
    sock_fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_USER);

    if (sock_fd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    /* Configure local address */
    memset(&src_addr, 0, sizeof(src_addr));

    src_addr.nl_family = AF_NETLINK;
    src_addr.nl_pid = getpid();

    if (bind(sock_fd,
             (struct sockaddr *)&src_addr,
             sizeof(src_addr)) < 0) {
        perror("bind");
        close(sock_fd);
        return EXIT_FAILURE;
    }

    /* Configure kernel address */
    memset(&dest_addr, 0, sizeof(dest_addr));

    dest_addr.nl_family = AF_NETLINK;
    dest_addr.nl_pid = 0;
    dest_addr.nl_groups = 0;

    /* Allocate Netlink message */
    nlh = malloc(NLMSG_SPACE(MAX_PAYLOAD));

    if (!nlh) {
        perror("malloc");
        close(sock_fd);
        return EXIT_FAILURE;
    }

    printf("Connected to Netlink kernel module!\n");
    printf("Enter a message (type exit to quit).\n");

    while (1) {
        printf("\nYou: ");
        fflush(stdout);

        if (!fgets(input, sizeof(input), stdin))
            break;

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0)
            break;

        if (strlen(input) == 0)
            continue;

        memset(nlh, 0, NLMSG_SPACE(MAX_PAYLOAD));

        nlh->nlmsg_len = NLMSG_LENGTH(strlen(input) + 1);
        nlh->nlmsg_pid = getpid();
        nlh->nlmsg_flags = 0;

        memcpy(NLMSG_DATA(nlh), input, strlen(input) + 1);

        /* Prepare message */
        memset(&iov, 0, sizeof(iov));
        iov.iov_base = nlh;
        iov.iov_len = nlh->nlmsg_len;

        memset(&msg, 0, sizeof(msg));
        msg.msg_name = &dest_addr;
        msg.msg_namelen = sizeof(dest_addr);
        msg.msg_iov = &iov;
        msg.msg_iovlen = 1;

        /* Send message to kernel */
        printf("Sending to kernel: %s\n", input);

        result = sendmsg(sock_fd, &msg, 0);

        if (result < 0) {
            perror("sendmsg");
            break;
        }

        /* Receive response */
        memset(nlh, 0, NLMSG_SPACE(MAX_PAYLOAD));

        iov.iov_base = nlh;
        iov.iov_len = NLMSG_SPACE(MAX_PAYLOAD);

        result = recvmsg(sock_fd, &msg, 0);

        if (result < 0) {
            perror("recvmsg");
            break;
        }

        if (result < NLMSG_HDRLEN ||
            !NLMSG_OK(nlh, result)) {
            fprintf(stderr, "Invalid response from kernel\n");
            continue;
        }

        printf("Kernel: %s\n", (char *)NLMSG_DATA(nlh));
    }

    free(nlh);
    close(sock_fd);

    printf("Userspace application closed.\n");

    return EXIT_SUCCESS;
}
