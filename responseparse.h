/*
* **********************************************************************
* 
* HTTP response parsing, extracting URLs from an HTML document.
* 
* **********************************************************************
*/
#pragma once
#include "cvector.h"
#include "curlaux.h"


/*
* Returns an all-lowercase copy of the provided string. The returned copy
* is heap-allocated and must be freed manually after use.
* 
* Parameters:
* 
* @str [in] -> String to be copied.
* 
* Return value: Pointer to the heap-allocated, all-lowercase copy of the provided string.
*/
char* uncapitalize(const char* str);


/*
* Checks whether the 2 URLs provided have the same root domain.
* 
* Parameters:
* 
* @url1 [in] -> First URL.
* 
* @url2 [in] -> Second URL.
* 
* Return value: If the URLs have a matching root domain, 1, otherwise 0.
*/
flag sameDomain(char* url1, char* url2);


/*
* Checks whether provided URL vector contains the provided URL, given the
* provided work mode. In strict work mode, URLs containing the same root 
* domain are treated as identical.
* 
* Parameters:
* 
* @urlArr [in] -> The URL vector to check.
* 
* @url [in] -> the URL whose presence in the URL vector is to be tested.
* 
* @workMode [in] -> Strictness of the criteria for matching URLs.
*/
flag isIn(vector* urlArr, char* url, char* workMode);

/*
* Cleans up the URL by removing anything other than the domain name from it.
* 
* Parameters:
* 
* @url [in] -> URL to be cleaned up.
*/
void cleanup(char* url);


/*
* Parses the HTTP response body, extracting all URLs, adding those not already
* present in the URL vector (according to the work mode).
* 
* Parameters:
* 
* @meme [in] -> Pointer to the memory struct with the buffer containing the HTTP response body.
* 
* @urlArr [in, out] -> URL vector to add URLs to.
* 
* @workMode [in] -> The work mode which determines which URLs are to be added, and which not.
*/
void parseResponse(memory* mem, vector* urlArr, char* workMode);