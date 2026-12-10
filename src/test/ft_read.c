#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

ssize_t ft_read(int fd, void *buf, size_t count);

void test_ft_read()
{
	char buffer[100];
	int fd = open("test.txt", O_RDONLY);

	memset(buffer, 0, sizeof(buffer));
	printf("Tape quelque chose puis Entree :\n");

	ssize_t ret = ft_read(0, buffer, sizeof(buffer) - 1);
	printf("ft_read a lu %zd octet(s) : %s", ret, buffer);

	ret = ft_read(fd, buffer, sizeof(buffer) - 1);
	printf("ft_read a lu %zd octet(s) : %s\n", ret, buffer);

	ret = ft_read(-1, buffer, sizeof(buffer));
	printf("ft_read sur un fd invalide a retourne %zd\n", ret);
	printf("errno = %d (%s)\n", errno, strerror(errno));
}
