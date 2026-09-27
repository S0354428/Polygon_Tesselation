#include <stdio.h>
#include <stdlib.h>
#include "tessellate.h"
#include "mathlib.h"

/*  Private helpers                                                   */
/* 1 if any vertex in v[0..count-1] OTHER THAN the three at indices
 * ia, ib, ic lies inside (or on the edge of) triangle tri. */
static int any_vertex_inside(const struct vertex_type_2D *v, size_t count,
                             size_t ia, size_t ib, size_t ic,
                             struct triangle_type_2D tri)
{
    for (size_t j = 0; j < count; j++) {
        if (j == ia || j == ib || j == ic) continue;
        if (point_in_triangle(v[j], tri)) return 1;
    }
    return 0;
}

/* Delete v[index] by shifting everything after it down one slot. */
static void remove_vertex(struct vertex_type_2D *v, size_t *count, size_t index)
{
    for (size_t j = index; j + 1 < *count; j++) v[j] = v[j + 1];
    (*count)--;
}

/*  Ear clipping                                                      */
int tessellate(const VERTEX_LIST *polygon, TRIANGLE_LIST *out)
{
    size_t n = polygon->count;

    if (n < 3) {
        printf("Tessellation needs at least 3 vertices.\n");
        return 0;
    }

    /* Work on an array copy: ear clipping deletes vertices and needs the
     * previous/next neighbor of each one, which is easy with an array. */
    struct vertex_type_2D *v = malloc(n * sizeof *v);
    if (!v) return 0;

    size_t filled = 0;
    for (const VERTEX_TYPE_2D_NODE *cur = polygon->head; cur; cur = cur->next)
        v[filled++] = cur->vertex;

    /* The algorithm assumes counter-clockwise order. The sign of the
     * polygon's signed area tells us which way it was clicked. */
    double area = polygon_signed_area(v, n);

    if (doubles_equal(area, 0.0)) {
        printf("Tessellation failed: the polygon has no area.\n");
        free(v);
        return 0;
    }
    if (area < 0.0) {
        printf("Polygon was drawn clockwise; reversing vertex order for tessellation.\n");
        for (size_t i = 0; i < n / 2; i++) {
            struct vertex_type_2D tmp = v[i];
            v[i] = v[n - 1 - i];
            v[n - 1 - i] = tmp;
        }
    }

    size_t remaining = n;      /* vertices still in the working polygon */
    int ok = 1;

    while (remaining > 3 && ok) {
        int clipped = 0;

        for (size_t k = 0; k < remaining && !clipped; k++) {
            size_t prev = (k + remaining - 1) % remaining;
            size_t next = (k + 1) % remaining;
            int turn = orientation(v[prev], v[k], v[next]);

            if (turn == 0) {
                /* v[k] sits on a straight line between its neighbors, so
                 * it adds nothing to the shape. Drop it, no triangle. */
                remove_vertex(v, &remaining, k);
                clipped = 1;
            }
            else if (turn > 0) {
                /* Convex corner: it's an ear if no other vertex is inside. */
                struct triangle_type_2D tri = make_triangle(v[prev], v[k], v[next]);

                if (!any_vertex_inside(v, remaining, prev, k, next, tri)) {
                    if (!triangle_list_append(out, tri)) { ok = 0; break; }
                    remove_vertex(v, &remaining, k);
                    clipped = 1;
                }
            }
            /* turn < 0 is a reflex corner, which can never be an ear. */
        }

        if (!clipped && ok) {
            printf("Tessellation failed: no ear found (is the polygon simple?).\n");
            ok = 0;
        }
    }

    /* Three vertices left: that's the last triangle. */
    if (ok && remaining == 3 && orientation(v[0], v[1], v[2]) != 0) {
        struct triangle_type_2D last = make_triangle(v[0], v[1], v[2]);
        if (!triangle_list_append(out, last)) ok = 0;
    }

    free(v);
    return ok;
}
