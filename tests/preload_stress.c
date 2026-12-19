
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_COUNT 100

int main(void)
{
	char *blocks[BLOCK_COUNT];
	size_t i;

	/* 1. Allocations de tailles différentes */
	for (i = 0; i < BLOCK_COUNT; i++)
	{
		size_t size = 16 + (i * 37);

		blocks[i] = malloc(size);
		if (!blocks[i])
		{
			printf("FAIL: malloc at index %zu\n", i);
			return 1;
		}
		memset(blocks[i], (int)(i % 256), size);
	}

	/* 2. Vérification des données */
	for (i = 0; i < BLOCK_COUNT; i++)
	{
		if ((unsigned char)blocks[i][0] != (unsigned char)(i % 256))
		{
			printf("FAIL: data corruption at index %zu\n", i);
			return 1;
		}
	}

	/* 3. Réallocations */
	for (i = 0; i < BLOCK_COUNT; i += 2)
	{
		char *tmp = realloc(blocks[i], 2048 + i * 10);

		if (!tmp)
		{
			printf("FAIL: realloc at index %zu\n", i);
			return 1;
		}
		blocks[i] = tmp;

		if ((unsigned char)blocks[i][0] != (unsigned char)(i % 256))
		{
			printf("FAIL: realloc data at index %zu\n", i);
			return 1;
		}
	}

	/* 4. Libérations dans un ordre différent */
	for (i = BLOCK_COUNT; i > 0; i--)
		free(blocks[i - 1]);

	printf("PRELOAD STRESS TEST: PASS\n");
	return 0;
}
