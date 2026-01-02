#include <stdlib.h>
#include <string.h>
#include "cvector.h"

void append(vector* vec, char* string)
{
	if (!vec->strArr)
	{
		vec->strArr = (char**)malloc((vec->totalSize += 100) * sizeof(char*));
		if (!vec->strArr)
		{
			fprintf(stderr, "Malloc error in append.\n");
			return;
		}
	}
	if (vec->nMemb == vec->totalSize)
	{
		char** tmp = (char**)realloc(vec->strArr, ((vec->totalSize *= 10) * sizeof(char*)));
		if (!tmp)
			return;
		vec->strArr = tmp;
	}
	vec->nMemb++;
	char* temp = strdup(string);
	if (!temp)
		return;
	vec->strArr[vec->nMemb - 1] = temp;
}

void fvec(vector* vec)
{
	if (!vec || !vec->strArr)
		return;
	for (int i = 0; i < vec->nMemb; i++)
	{
		if (vec->strArr[i])
		{
			free(vec->strArr[i]);
			vec->strArr[i] = NULL;
		}
	}
	free(vec->strArr);
	vec->strArr = NULL;
}

void printUrls(vector* urlArr)
{
	if (!urlArr->strArr)
		return;
	for (size_t i = 0; i < urlArr->nMemb; i++)
		printf("%s\n", urlArr->strArr[i]);
}