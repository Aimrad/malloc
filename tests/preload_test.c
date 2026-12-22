#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_malloc.h"

int main(void)
{
	char *tiny = malloc(100);
	show_alloc_mem();
	char *small = malloc(1023);
	show_alloc_mem();
	char *large = malloc(2000);
	show_alloc_mem();

	if (!tiny || !small || !large)
		return 1;

	strcpy(tiny, "Hello depuis tiny !");
	printf("%s\n", tiny);

	strcpy(small, "Hello depuis small !");
	printf("%s\n", small);

	strcpy(large, "Hello depuis large !");
	printf("%s\n", large);

	free(tiny);
	show_alloc_mem();
	free(small);
	free(large);
	return 0;
}