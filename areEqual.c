#include <math.h>
#include <stdio.h>
#include "structs.h"

#ifndef EQUALITY_CHECK
#define EQUALITY_CHECK

bool areEqual( VERTEX_TYPE_2D_NODE* vertex1,
		VERTEX_TYPE_2D_NODE* vertex2){
	double TOLERANCE = 0.000001;
	bool equal = False;

	if((fabs(vertex1 -> vertex.x - vertex2 -> vertex.x) <= TOLERANCE) &&
			(fabs(vertex1 -> vertex.y - vertex2 -> vertex.y)<= TOLERANCE)){
		equal = True; 
	}
		return equal; 
}

#endif
