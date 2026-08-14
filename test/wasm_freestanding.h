#pragma once

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void* memcpy( void* destination, const void* source, size_t size );
void* memmove( void* destination, const void* source, size_t size );
void* memset( void* destination, int value, size_t size );
int memcmp( const void* left, const void* right, size_t size );
char* strncpy( char* destination, const char* source, size_t size );
int strcmp( const char* left, const char* right );
size_t strlen( const char* string );
