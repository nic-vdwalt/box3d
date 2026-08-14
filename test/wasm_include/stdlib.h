#pragma once

#include <stddef.h>

void* malloc( size_t size );
void free( void* memory );
void qsort( void* base, size_t count, size_t size, int ( *compare )( const void*, const void* ) );
