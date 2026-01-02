#include <string.h>
#include <stdlib.h>
#include "curlaux.h"

size_t wfunc(char* data, size_t size, size_t nmemb, memory* mem)
{
	size_t totalsize = size * nmemb;
	char* tmp = (char*)realloc(mem->data, mem->size + totalsize + 1);
	if (!tmp)
	{
		fprintf(stderr, "Realloc error.\n");
		return 0;
	}
	mem->data = tmp;
	memcpy(mem->data + mem->size, data, totalsize);
	mem->size += totalsize;
	return totalsize;
}

CURLcode curldostuff(CURL** curl, char* URL)
{
	curl_easy_setopt(*curl, CURLOPT_URL, URL);
	CURLcode ccode = curl_easy_perform(*curl);
	return ccode;
}

flag curlsetup(CURL** curl, memory* mem, long timeoutMs, long minBandwidthLimit, long minBWTimeLimit)
{
	curl_global_init(CURL_GLOBAL_DEFAULT);
	*curl = curl_easy_init();
	if (!curl)
	{
		fprintf(stderr, "Error initializing curl:\n");
		return 1;
	}
	curl_easy_setopt(*curl, CURLOPT_FOLLOWLOCATION, 1);
	curl_easy_setopt(*curl, CURLOPT_WRITEFUNCTION, wfunc);
	curl_easy_setopt(*curl, CURLOPT_WRITEDATA, mem);
	curl_easy_setopt(*curl, CURLOPT_TIMEOUT_MS, timeoutMs);
	curl_easy_setopt(*curl, CURLOPT_LOW_SPEED_LIMIT, minBandwidthLimit);
	curl_easy_setopt(*curl, CURLOPT_LOW_SPEED_TIME, minBWTimeLimit);
	curl_easy_setopt(*curl, CURLOPT_USERAGENT, "CCrawl/1.0");
	return 0;
}

void curlcleanup(CURL** curl)
{
	curl_easy_cleanup(*curl);
	curl_global_cleanup();
}
