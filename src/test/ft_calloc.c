#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *ft_calloc(size_t nmemb, size_t size);

void test_ft_calloc()
{
	char *test = (char *)ft_calloc(12, sizeof(char));
	printf("test = ");
	for (size_t i = 0; i < 12; i++)
	{
		printf("%02x ", test[i]);
	}
	printf("\n");
	strcpy(test, "Hello world");
	printf("test data in = %s\n", test);
	free(test);

	printf("test overflow = %p\n", ft_calloc(3, SIZE_MAX));

	printf("test zero = %p\n", ft_calloc(0, 15));
}
