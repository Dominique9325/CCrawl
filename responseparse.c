#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "responseparse.h"

char* uncapitalize(const char* str)
{
	if (!str)
		return NULL;
	char* copyOfStr = (char*)malloc((strlen(str) + 1));
	if (!copyOfStr)
		return (char*)str;
	int i;
	for (i = 0; str[i] != '\0'; i++)
	{
		copyOfStr[i] = tolower(str[i]);
	}
	copyOfStr[i] = '\0';
	return copyOfStr;
}

flag sameDomain(char* url1, char* url2)
{
	flag sdf = 0;
	if (!url1 || !url2)
		return sdf;
	char* domainNameStart = strstr(url2, "://");
	if (!domainNameStart)
		return sdf;
	domainNameStart += 3;
	char* domainNameEnd = strchr(domainNameStart, '/');
	char* domainName = (char*)malloc(domainNameEnd - domainNameStart + 5);
	if (!domainName)
		return sdf;
	domainName = strncpy(domainName, domainNameStart, domainNameEnd - domainNameStart);
	domainName[domainNameEnd - domainNameStart] = '\0';
	if (strstr(url1, domainName))
		sdf = 1;
	free(domainName);
	return sdf;
}

flag isIn(vector* urlArr, char* url, char* workMode)
{
	if (!urlArr || !urlArr->strArr || !url)
		return 0;
	for (int i = 0; i < urlArr->nMemb; i++)
	{
		if (!strcmp(urlArr->strArr[i], url) || strstr(urlArr->strArr[i], url) || !strcmp(workMode, "strict") ? sameDomain(urlArr->strArr[i], url) : 0)
			return 1;
	}
	return 0;
}

void cleanup(char* url)
{
	if (!url)
		return;
	char* paramStart = strchr(url, '?');
	int i;
	if (paramStart)
	{
		for (i = paramStart - url; url[i] != '/'; i--);
		url[i + 1] = '\0';
	}
}

void parseResponse(memory* mem, vector* urlArr, char* workMode)
{
	if (!mem->data)
		return;
	char* urlStartAddr;
	char* htmlUncap = uncapitalize(mem->data);
	char* htmlUncapOffsetZero = htmlUncap;
	char* urlEndAddr = NULL;
	char* tmpBuffer = NULL;
	while ((urlStartAddr = strstr(htmlUncap, "href=\"http")))
	{
		urlStartAddr += strlen("href=\"");
		if ((*(urlStartAddr + 4) == ':' || tolower(*(urlStartAddr + 4)) == 's') && *(urlStartAddr + 5) == ':')
		{
			urlEndAddr = strchr(urlStartAddr, '"');
			if (!urlEndAddr)
				break;
			tmpBuffer = (char*)malloc((urlEndAddr - urlStartAddr) + 2);
			if (!tmpBuffer)
				break;
			memcpy((void*)tmpBuffer, (void*)urlStartAddr, urlEndAddr - urlStartAddr);
			tmpBuffer[urlEndAddr - urlStartAddr] = '\0';
			cleanup(tmpBuffer);
			if (!isIn(urlArr, tmpBuffer, workMode))
				append(urlArr, tmpBuffer);
			free(tmpBuffer);
			tmpBuffer = NULL;
			urlStartAddr = urlEndAddr + 1;
			htmlUncap = urlEndAddr + 1;
		}
		else
			htmlUncap++;
	}
	free(htmlUncapOffsetZero);
	htmlUncapOffsetZero = NULL;
	htmlUncap = NULL;
}
