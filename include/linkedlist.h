#ifndef LINKEDLIST_H
#define LINKEDLIST_H

/*
 * Three singly linked lists built on the node types in structs.h:
 *   VERTEX_LIST   - polygon vertices, in the order they were clicked
 *   SEGMENT_LIST  - polygon edges
 *   TRIANGLE_LIST - triangles (for the tessellation step)
 *
 * Each list keeps head, tail, and count, so append is O(1) and the
 * newest element is always list->tail. Nodes are heap-allocated and owned
 * by the list until you call the matching _destroy function.
 *
 * All functions that can fail return 1 on success, 0 on failure.
 */

#include <stddef.h>
#include "structs.h"

//Containers

typedef struct {
    VERTEX_TYPE_2D_NODE *head;
    VERTEX_TYPE_2D_NODE *tail;
    size_t count;
} VERTEX_LIST;

typedef struct {
    SEGMENT_TYPE_2D_NODE *head;
    SEGMENT_TYPE_2D_NODE *tail;
    size_t count;
} SEGMENT_LIST;

typedef struct {
    TRIANGLE_TYPE_2D_NODE *head;
    TRIANGLE_TYPE_2D_NODE *tail;
    size_t count;
} TRIANGLE_LIST;

//Vertex List
/* Initialize an empty list. Call before using. */
void vertex_list_init(VERTEX_LIST *list);

/* Add a vertex to the end of the list. Returns 0 on malloc failure. */
int  vertex_list_append(VERTEX_LIST *list, struct vertex_type_2D v);

/* Copy the vertex at index (0-based) into *out. Returns 0 if out of range. */
int  vertex_list_get(const VERTEX_LIST *list, size_t index, struct vertex_type_2D *out);

/* Print every vertex, one per line. */
void vertex_list_print(const VERTEX_LIST *list);

/* Returns 1 if a vertex at the same (x, y) is already in the list. */
int  vertex_list_contains(const VERTEX_LIST *list, struct vertex_type_2D v);

/* Free every node and reset to empty. Safe to call multiple times. */
void vertex_list_destroy(VERTEX_LIST *list);


//Segment List
void segment_list_init(SEGMENT_LIST *list);
int  segment_list_append(SEGMENT_LIST *list, struct segment_type_2D s);
int  segment_list_get(const SEGMENT_LIST *list, size_t index, struct segment_type_2D *out);
void segment_list_print(const SEGMENT_LIST *list);
void segment_list_destroy(SEGMENT_LIST *list);

/* Returns 1 if candidate properly crosses ANY segment already in the list. */
int  segment_list_intersects(const SEGMENT_LIST *list, struct segment_type_2D candidate);

//Triangle List
void triangle_list_init(TRIANGLE_LIST *list);

/* Also computes and stores the triangle's area in the node. */
int  triangle_list_append(TRIANGLE_LIST *list, struct triangle_type_2D t);
int  triangle_list_get(const TRIANGLE_LIST *list, size_t index, struct triangle_type_2D *out);
void triangle_list_print(const TRIANGLE_LIST *list);
void triangle_list_destroy(TRIANGLE_LIST *list);

#endif /* LINKEDLIST_H */
