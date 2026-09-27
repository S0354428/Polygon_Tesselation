#include "mathlib.h"

/*  Small private helpers (static = only visible inside this file)    */
static double absolute(double x) { return x < 0.0 ? -x : x; }
static double smaller(double a, double b) { return a < b ? a : b; }
static double larger(double a, double b)  { return a > b ? a : b; }

/* An endpoint p "touches" segment seg if it lies on seg but is NOT one of
 * seg's own endpoints. This is how shared polygon corners are allowed. */
static int endpoint_touches(struct vertex_type_2D p, struct segment_type_2D seg)
{
    if (vertices_equal(p, seg.vertex1) || vertices_equal(p, seg.vertex2))
        return 0;
    return point_on_segment(p, seg);
}

/*  Determinants                                                      */
double determinant_2x2(double matrix[2][2])
{
    return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
}

double determinant_3x3(double matrix[3][3])
{
    double minor0[2][2] = { { matrix[1][1], matrix[1][2] },
                            { matrix[2][1], matrix[2][2] } };
    double minor1[2][2] = { { matrix[1][0], matrix[1][2] },
                            { matrix[2][0], matrix[2][2] } };
    double minor2[2][2] = { { matrix[1][0], matrix[1][1] },
                            { matrix[2][0], matrix[2][1] } };

    return  matrix[0][0] * determinant_2x2(minor0)
          - matrix[0][1] * determinant_2x2(minor1)
          + matrix[0][2] * determinant_2x2(minor2);
}

/*  Equality                                                          */
int doubles_equal(double a, double b)
{
    return absolute(a - b) < EPSILON;
}

int vertices_equal(struct vertex_type_2D a, struct vertex_type_2D b)
{
    return doubles_equal(a.x, b.x) && doubles_equal(a.y, b.y);
}

/*  Cross product / orientation                                       */
double cross_2D(struct vertex_type_2D a,
                struct vertex_type_2D b,
                struct vertex_type_2D c)
{
    double matrix[2][2] = { { b.x - a.x, b.y - a.y },     /* row 0: b - a */
                            { c.x - a.x, c.y - a.y } };   /* row 1: c - a */

    return determinant_2x2(matrix);
}

int orientation(struct vertex_type_2D a,
                struct vertex_type_2D b,
                struct vertex_type_2D c)
{
    double d = cross_2D(a, b, c);

    if (d >  EPSILON) return  1;
    if (d < -EPSILON) return -1;
    return 0;
}

/*  Segments                                                          */
int point_on_segment(struct vertex_type_2D p, struct segment_type_2D s)
{
    /* Must be on the infinite line through the segment... */
    if (orientation(s.vertex1, s.vertex2, p) != 0) return 0;

    /* ...and inside the segment's bounding box (so, between its ends). */
    return p.x >= smaller(s.vertex1.x, s.vertex2.x) - EPSILON
        && p.x <= larger (s.vertex1.x, s.vertex2.x) + EPSILON
        && p.y >= smaller(s.vertex1.y, s.vertex2.y) - EPSILON
        && p.y <= larger (s.vertex1.y, s.vertex2.y) + EPSILON;
}

int segments_intersect(struct segment_type_2D s, struct segment_type_2D t)
{
    /* Which side of t are s's endpoints on? */
    int o1 = orientation(t.vertex1, t.vertex2, s.vertex1);
    int o2 = orientation(t.vertex1, t.vertex2, s.vertex2);

    /* Which side of s are t's endpoints on? */
    int o3 = orientation(s.vertex1, s.vertex2, t.vertex1);
    int o4 = orientation(s.vertex1, s.vertex2, t.vertex2);

    /* Proper crossing: each segment's endpoints are on opposite sides of
     * the other segment. */
    if (o1 * o2 < 0 && o3 * o4 < 0) return 1;

    /* Touching / overlapping: an endpoint of one lies on the other.
     * Shared endpoints are excluded inside endpoint_touches. */
    if (endpoint_touches(s.vertex1, t)) return 1;
    if (endpoint_touches(s.vertex2, t)) return 1;
    if (endpoint_touches(t.vertex1, s)) return 1;
    if (endpoint_touches(t.vertex2, s)) return 1;

    return 0;
}

/*  Triangles                                                         */
double triangle_signed_area(struct triangle_type_2D t)
{
    double matrix[3][3] = {
        { t.vertex1.x, t.vertex1.y, t.vertex1.w },
        { t.vertex2.x, t.vertex2.y, t.vertex2.w },
        { t.vertex3.x, t.vertex3.y, t.vertex3.w }
    };

    return determinant_3x3(matrix) / 2.0;
}

double triangle_area(struct triangle_type_2D t)
{
    return absolute(triangle_signed_area(t));
}

int point_in_triangle(struct vertex_type_2D p, struct triangle_type_2D t)
{
    /* Which side of each edge is p on? */
    int o1 = orientation(t.vertex1, t.vertex2, p);
    int o2 = orientation(t.vertex2, t.vertex3, p);
    int o3 = orientation(t.vertex3, t.vertex1, p);

    /* Inside (or on an edge) means p is never on the left of one edge and
     * the right of another. */
    int has_negative = (o1 < 0) || (o2 < 0) || (o3 < 0);
    int has_positive = (o1 > 0) || (o2 > 0) || (o3 > 0);

    return !(has_negative && has_positive);
}

/*  Polygons                                                          */
double polygon_signed_area(const struct vertex_type_2D *v, size_t n)
{
    double total = 0.0;

    for (size_t i = 0; i < n; i++) {
        size_t j = (i + 1) % n;             /* wraps around to close the polygon */
        double matrix[2][2] = { { v[i].x, v[i].y },
                                { v[j].x, v[j].y } };
        total += determinant_2x2(matrix);
    }
    return total / 2.0;
}
