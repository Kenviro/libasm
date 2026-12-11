#include <stdio.h>

void test_ft_strlen();
void test_ft_strcpy();
void test_ft_strcmp();
void test_ft_write();
void test_ft_read();
void test_ft_strdup();
void test_ft_calloc();
void test_ft_atoi_base();
void test_list_functions();
void test_ft_simd_memchr();

int main()
{
	printf("|| test ft_strlen ||\n");
	test_ft_strlen();

	printf("\n\n|| test ft_strcpy ||\n");
	test_ft_strcpy();

	printf("\n\n|| test ft_strcmp ||\n");
	test_ft_strcmp();

	printf("\n\n|| test ft_write ||\n");
	test_ft_write();

	printf("\n\n|| test ft_read ||\n");
	test_ft_read();

	printf("\n\n|| test ft_strdup ||\n");
	test_ft_strdup();

	printf("\n\n|| test ft_calloc ||\n");
	test_ft_calloc();

	printf("\n\n|| test ft_atoi_base ||\n");
	test_ft_atoi_base();

	printf("\n\n|| test list functions ||\n");
	test_list_functions();

	printf("\n\n|| test ft_simd_memchr ||\n");
	test_ft_simd_memchr();

	return 0;
}
