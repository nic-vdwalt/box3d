#include "wasm_freestanding.h"

void* memcpy( void* destination, const void* source, size_t size )
{
	unsigned char* destinationBytes = destination;
	const unsigned char* sourceBytes = source;
	for ( size_t index = 0; index < size; ++index )
	{
		destinationBytes[index] = sourceBytes[index];
	}
	return destination;
}

void* memmove( void* destination, const void* source, size_t size )
{
	unsigned char* destinationBytes = destination;
	const unsigned char* sourceBytes = source;
	if ( destinationBytes < sourceBytes )
	{
		for ( size_t index = 0; index < size; ++index )
		{
			destinationBytes[index] = sourceBytes[index];
		}
	}
	else if ( destinationBytes > sourceBytes )
	{
		for ( size_t index = size; index > 0; --index )
		{
			destinationBytes[index - 1] = sourceBytes[index - 1];
		}
	}
	return destination;
}

void* memset( void* destination, int value, size_t size )
{
	unsigned char* destinationBytes = destination;
	for ( size_t index = 0; index < size; ++index )
	{
		destinationBytes[index] = (unsigned char)value;
	}
	return destination;
}

int memcmp( const void* left, const void* right, size_t size )
{
	const unsigned char* leftBytes = left;
	const unsigned char* rightBytes = right;
	for ( size_t index = 0; index < size; ++index )
	{
		if ( leftBytes[index] != rightBytes[index] )
		{
			return (int)leftBytes[index] - (int)rightBytes[index];
		}
	}
	return 0;
}

char* strncpy( char* destination, const char* source, size_t size )
{
	size_t index = 0;
	for ( ; index < size && source[index] != '\0'; ++index )
	{
		destination[index] = source[index];
	}
	for ( ; index < size; ++index )
	{
		destination[index] = '\0';
	}
	return destination;
}

int strcmp( const char* left, const char* right )
{
	while ( *left != '\0' && *left == *right )
	{
		left += 1;
		right += 1;
	}
	return (int)(unsigned char)*left - (int)(unsigned char)*right;
}

size_t strlen( const char* string )
{
	size_t length = 0;
	while ( string[length] != '\0' )
	{
		length += 1;
	}
	return length;
}
