#ifndef MATHLIB_H
#define MATHLIB_H

/*
 * mathlib - the math used by the polygon program.
 */

#include <stddef.h>
#include "structs.h"

/* Two doubles closer together than this are treated as equal, and a
 * determinant smaller than this is treated as zero. */
#define EPSILON 1e-9

//Determinants
double determinant_2x2(double matrix[2][2]);

/* 3x3 determinant, expanded along the first row using 2x2 minors.     */
double determinant_3x3(double matrix[3][3]);

//areEqual
/* 1 if a and b differ by less than EPSILON. */
int doubles_equal(double a, double b);

/* 1 if a and b are at the same (x, y). Only x and y are compared, so the
 * initial_point flag and w are ignored. */
int vertices_equal(struct vertex_type_2D a, struct vertex_type_2D b);

//Cross and Orientation

/* 2D cross product (b - a) x (c - a), computed as the 2x2 determinant
 * of the rows (b - a) and (c - a).
 *   > 0 : c is left of a->b  (counter-clockwise turn)
 *   < 0 : c is right of a->b (clockwise turn)
 *   = 0 : a, b, c are collinear                                        */
double cross_2D(struct vertex_type_2D a,
                struct vertex_type_2D b,
                struct vertex_type_2D c);

/* Sign of cross_2D with EPSILON applied: +1 (CCW), -1 (CW), 0 (collinear). */
int orientation(struct vertex_type_2D a,
                struct vertex_type_2D b,
                struct vertex_type_2D c);

//Segments

/* 1 if p lies on the segment s (collinear with it and between its ends,
 * endpoints included). */
int point_on_segment(struct vertex_type_2D p, struct segment_type_2D s);

//Segments intersect
int segments_intersect(struct segment_type_2D s, struct segment_type_2D t);

//Triangles
/* Signed area = (1/2) * the 3x3 determinant with rows [x y w] for each
 * vertex. Positive if the vertices are counter-clockwise, negative if
 * clockwise. */
double triangle_signed_area(struct triangle_type_2D t);

/* Unsigned area of the triangle. */
double triangle_area(struct triangle_type_2D t);

/* 1 if p is inside the triangle or on one of its edges (works for either
 * winding order), 0 if it is strictly outside. Used by ear clipping. */
int point_in_triangle(struct vertex_type_2D p, struct triangle_type_2D t);

//Polygons
/* Signed area of an n-sided polygon using the shoelace formula. Positive if
 * vertices are CCW, negative if CW. */
double polygon_signed_area(const struct vertex_type_2D *v, size_t n);

#endif /* MATHLIB_H */
