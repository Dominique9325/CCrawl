/*
* *****************************************************************************
* 
* My own data structure vaguely mimicking the C++ STL Vector data structure.
* 
* *****************************************************************************
*/

#pragma once
#include <curl/curl.h>
#include <stdio.h>

/*
* Dynamic array-type struct for holding strings.
* 
* @strArr -> The dynamic array of strings.
* 
* @nMemb -> Total number of strings.
* 
* @totalSize -> Total current capacity of the array.
*/
typedef struct vector
{
	char** strArr;
	size_t nMemb;
	size_t totalSize;
}vector;


/*
* Copies the provided element to the end of the vector.
* 
* Parameters:
* 
* @vec [in, out] -> Vector to copy the element to.
* 
* @string [in] -> The element to be copied to the vector.
*/
void append(vector* vec, char* string);


/*
* Frees the vector.
* 
* Parameters:
* 
* @vec [in] -> Vector to free.
*/
void fvec(vector* vec);


/*
* Prints all the URLs contained in urlArr.
* 
* Parameters:
* 
* @urlArr [in] -> The vector containing the URLs.
*/
void printUrls(vector* urlArr);