#include <stdio.h>
#include "structs.h"

struct vertex_type_2D make_vertex(double x, double y, int initial_point)
{
    struct vertex_type_2D v;
    v.x = x;
    v.y = y;
    v.w = 1.0;
    v.initial_point = initial_point;
    return v;
}

struct segment_type_2D make_segment(struct vertex_type_2D v1, struct vertex_type_2D v2)
{
    struct segment_type_2D s;
    s.vertex1 = v1;
    s.vertex2 = v2;
    return s;
}

struct triangle_type_2D make_triangle(struct vertex_type_2D v1,
                                      struct vertex_type_2D v2,
                                      struct vertex_type_2D v3)
{
    struct triangle_type_2D t;
    t.vertex1 = v1;
    t.vertex2 = v2;
    t.vertex3 = v3;
    return t;
}

void print_vertex(struct vertex_type_2D v)
{
    printf("(%f, %f)%s", v.x, v.y, v.initial_point ? " [start]" : "");
}

void print_segment(struct segment_type_2D s)
{
    print_vertex(s.vertex1);
    printf(" -> ");
    print_vertex(s.vertex2);
    printf("\n");
}
