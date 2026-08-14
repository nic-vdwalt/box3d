#pragma once

#include <stdarg.h>
#include <stddef.h>

typedef struct b3WasmFile FILE;

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

FILE* fopen( const char* path, const char* mode );
int fclose( FILE* stream );
int fseek( FILE* stream, long offset, int origin );
long ftell( FILE* stream );
size_t fread( void* destination, size_t size, size_t count, FILE* stream );
size_t fwrite( const void* source, size_t size, size_t count, FILE* stream );
int printf( const char* format, ... );
int fprintf( FILE* stream, const char* format, ... );
int fscanf( FILE* stream, const char* format, ... );
int snprintf( char* buffer, size_t size, const char* format, ... );
int vsnprintf( char* buffer, size_t size, const char* format, va_list args );
