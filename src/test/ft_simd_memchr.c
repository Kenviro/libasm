#include <stddef.h>
#include <stdio.h>

void *ft_simd_memchr(const void *s, int c, size_t n);

void test_ft_simd_memchr()
{
	char *test = "1234056789";

	printf("test = %p\nft_simd_memchr = %p\n\n", &(test[4]),
		   ft_simd_memchr(test, 48, 10));

	printf("dont work = %p\n", ft_simd_memchr(test, 48, 3));

	printf("dont work2 = %p\n", ft_simd_memchr(test, 40, 15));

	printf("dont work3 = %p\n", ft_simd_memchr(NULL, 40, 15));
}
