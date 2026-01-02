/*
* ********************************************************************************
* 
* Auxiliary functions for abstracting away the operation details of libcurl.
* 
* ********************************************************************************
*/

#pragma once
#include <curl/curl.h>

typedef unsigned char flag;


/*
* Used for receiving response data.
* 
* @data -> data buffer
* 
* @size -> the amount of data in the buffer.
*/
typedef struct memory
{
	char* data;
	size_t size;
}memory;

/*
* A writing callback for libcurl, used to write incoming HTTP response data to a buffer.
* 
* Parameters:
* 
* @data [in] -> Buffer containing the data provided by libcurl.
* 
* @size [in] -> The size of each element in the buffer, provided by libcurl.
* 
* @nmemb [in] -> The total number of elements in the buffer, provided by libcurl.
* 
* @mem [out] -> Pointer to a memory struct to write incoming data to.
* 
* Return value: Number of bytes written.
* 
*/
size_t wfunc(char* data, size_t size, size_t nmemb, memory* mem);


/*
* Initiates a curl HTTP request to the URL provided.
* 
* @curl [in, out] -> Pointer to a curl struct pointer, pointing to the CURL struct for the CURLOPT_URL option to be set.
* 
* @URL [in] -> URL to direct an HTTP request to.
* 
* Return value: If the operation is successful, the return value is CURLE_OK, otherwise it's a libcurl-specific error code.
*/
CURLcode curldostuff(CURL** curl, char* URL);


/*
* Initializes libcurl, as well as initializing the CURL struct provided, setting curl options such as minimum allowed bandwidth,
* timeout limit for a request, maximum allowed time at the minimal allowed bandwidth, the curl output buffer (struct mem in this case) and
* the writing callback function.
* 
* Parameters: 
* 
* @curl [out] -> Curl struct to be initialized.
* 
* @mem [in] -> The designated buffer to hold incoming response data.
* 
* @timeoutMs [in] -> Timeout limit for a request.
* 
* @minBandwidthLimit [in] -> Minimum allowed bandwidth for a request.
* 
* @minBWTimeLimit [in] -> Timeout limit for minimum bandwidth.
* 
* Return value: 0 if initialization is successful, 1 if an error occurs.
*/
flag curlsetup(CURL** curl, memory* mem, long timeoutMs, long minBandwidthLimit, long minBWTimeLimit);

/*
* Cleans up the curl library and the curl struct provided.
* 
* Parameters:
* 
* @curl [in] -> Pointer to the curl struct to be cleaned up.
*/
void curlcleanup(CURL** curl);