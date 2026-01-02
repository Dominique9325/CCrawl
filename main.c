#include <stdlib.h>
#include <stdio.h>
#include "curlaux.h"
#include "cvector.h"
#include "responseparse.h"
#define DEFAULT_TIMEOUT 2000
#define DEFAULT_MBW_LIMIT 10;
#define DEFAULT_MBW_TIME_LIMIT 5;

int main(int argc, char** argv)
{
	if (argc < 2)
	{
		fprintf(stderr, "Error: invalid number of arguments.\n");
		return 1;
	}
	printf("This might take a while, please be patient...\n");
	int searchBreadth = argc >= 3 ? atoi(argv[2]) : 20;
	char* opMode = "normal";
	long timeoutMs = DEFAULT_TIMEOUT;
	long minBandwidthLimit = DEFAULT_MBW_LIMIT;
	long minBWTimeLimit = DEFAULT_MBW_TIME_LIMIT;
	for (int i = 3; i < argc; i++)
	{
		if (strstr(argv[i], "--work-mode="))
		{
			opMode = (argv[i] + 12) ? (argv[i] + 12) : "normal";
		}
		else if (strstr(argv[i], "--set-timeout="))
		{
			timeoutMs = atol(argv[i] + 14) ? atol(argv[i] + 14) : DEFAULT_TIMEOUT;
		}
		else if (strstr(argv[i], "--set-min-bandwidth="))
		{
			minBandwidthLimit = atol(argv[i] + 20) ? atol(argv[i] + 20) : DEFAULT_MBW_LIMIT;
		}
		else if (strstr(argv[i], "--set-min-bandwidth-time="))
		{
			minBWTimeLimit = atol(argv[i] + 25) ? atol(argv[i] + 25) : DEFAULT_MBW_TIME_LIMIT;
		}
	}
	time_t startClock = clock();
	memory mem = { NULL,0 };
	CURLcode ccode = CURLE_OK;
	CURL* curl = NULL;
	if (curlsetup(&curl, &mem, timeoutMs, minBandwidthLimit, minBWTimeLimit))
		return 1;
	vector urlArr = { NULL, 0, 0 };
	append(&urlArr, argv[1]);
	int urlIndex = 0;
	int errorCnt = 0;
	while (urlIndex < (searchBreadth ? searchBreadth + errorCnt : urlArr.nMemb) && urlIndex < urlArr.nMemb)
	{
		if (urlArr.strArr)
			ccode = curldostuff(&curl, urlArr.strArr[urlIndex++]);
		if (ccode == CURLE_FAILED_INIT || ccode == CURLE_OUT_OF_MEMORY)
		{
			fprintf(stderr, "CURL Fatal Error: %s\nAborting operation...", curl_easy_strerror(ccode));
			curlcleanup(&curl);
			if (mem.data)
				free(mem.data);
			fvec(&urlArr);
			return 1;
		}
		if (ccode != CURLE_OK)
		{
			fprintf(stderr, "Error: %s\n", curl_easy_strerror(ccode));
			errorCnt++;
		}
		if (mem.data)
			mem.data[mem.size] = '\0';
		parseResponse(&mem, &urlArr, opMode);
		if (mem.data)
		{
			free(mem.data);
			mem.data = NULL;
		}
		mem.size = 0;
	}
	printUrls(&urlArr);
	time_t endClock = clock();
	printf("\n\nNumber of errors: %d\nTotal number of URLs: %zu\nTime elapsed: %ju s\nSearch breadth: %d\n", errorCnt, urlArr.nMemb, (endClock - startClock) / CLOCKS_PER_SEC, urlIndex - errorCnt);
	fvec(&urlArr);
	curlcleanup(&curl);
	return 0;
}