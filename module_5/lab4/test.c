#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
	char buf[256];
	ssize_t n;
	const char *text = "Привет из userspace!\n";

	int fd = open("/dev/chardev", O_RDWR);
	if (fd < 0) { perror("open"); return 1; }

	n = read(fd, buf, sizeof(buf) - 1);
	if (n < 0) { perror("read"); return 1; }
	buf[n] = '\0';
	printf("Начальное сообщение: %s", buf);

	if (write(fd, text, strlen(text)) < 0) { perror("write"); return 1; }

	lseek(fd, 0, SEEK_SET);          /* вернуться к началу для повторного чтения */
	n = read(fd, buf, sizeof(buf) - 1);
	buf[n > 0 ? n : 0] = '\0';
	printf("После записи: %s", buf);

	close(fd);
	return 0;
}