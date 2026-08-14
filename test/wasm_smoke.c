#include "box3d/box3d.h"

static unsigned char arena[16 * 1024 * 1024];
static size_t cursor;
static uint64_t ticks;

uint64_t b3PlatformTicks( void )
{
	return ticks;
}

static void* testAlloc( int32_t size, int32_t alignment )
{
	uintptr_t start = ( (uintptr_t)( arena + cursor ) + (uintptr_t)alignment - 1 ) & ~( (uintptr_t)alignment - 1 );
	cursor = (size_t)( start - (uintptr_t)arena ) + (size_t)size;
	return cursor <= sizeof( arena ) ? (void*)start : NULL;
}

static void testFree( void* memory )
{
	(void)memory;
}

int main( void )
{
	b3SetAllocator( testAlloc, testFree );

	uint64_t start = b3GetTicks();
	ticks = 2500;
	if ( b3GetMillisecondsAndReset( &start ) != 2.5f || start != ticks )
	{
		return 1;
	}

	ticks = 2000;
	if ( b3GetMillisecondsAndReset( &start ) != 0.0f || start != ticks )
	{
		return 2;
	}

	float angle = b3UnwindAngle( 3.0f * B3_PI );
	if ( angle < -B3_PI || angle > B3_PI )
	{
		return 3;
	}

	b3WorldDef worldDef = b3DefaultWorldDef();
	b3WorldId worldId = b3CreateWorld( &worldDef );
	if ( b3World_IsValid( worldId ) == false )
	{
		return 4;
	}
	b3DestroyWorld( worldId );
	return 0;
}
