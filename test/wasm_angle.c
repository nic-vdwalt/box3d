#include "box3d/math_functions.h"

#include <float.h>

#define B3_EXPORT( name ) __attribute__( ( export_name( name ) ) )

B3_EXPORT( "box3d_unwind_angle" )
float box3dUnwindAngle( float radians )
{
	return b3UnwindAngle( radians );
}

B3_EXPORT( "box3d_float_max" )
float box3dFloatMax( void )
{
	return FLT_MAX;
}
