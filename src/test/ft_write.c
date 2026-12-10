#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int ft_write(int fd, char *s, size_t count);

void test_ft_write()
{
	int ret;
	int fd = open("test.txt", O_CREAT | O_WRONLY, 0777);
	ft_write(0, "this print\n\0", strlen("this print\n\0"));
	ret = ft_write(-1, "this error\n\0", strlen("this error\n\0"));
	ft_write(fd, "print in file", strlen("print in file"));
	printf("return = %i\nerrno = %d\n", ret, errno);
	close(fd);
}
