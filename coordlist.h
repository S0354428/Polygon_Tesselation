#ifndef COORDLIST_H
#define COORDLIST_H

/*
 * coordlist - simple singly linked list of (x, y) coordinates.
 * Nodes are heap-allocated; the list owns them until you free/destroy.
 */

typedef struct Coord {
    int x;
    int y;
    struct Coord *next;
} Coord;

/* Opaque-ish handle: just a pointer to the head node (NULL = empty list) */
typedef struct {
    Coord *head;
    size_t count;
} CoordList;

/* Initialize an empty list (does not allocate). Call before using. */
void coordlist_init(CoordList *list);

/* Push a new (x, y) onto the front of the list. Returns 1 on success, 0 on malloc failure. */
int coordlist_push(CoordList *list, int x, int y);

/* Append a new (x, y) onto the end of the list. Returns 1 on success, 0 on malloc failure. */
int coordlist_append(CoordList *list, int x, int y);

/* Pop the front coordinate off the list into *out_x, *out_y.
 * Returns 1 if a coordinate was popped, 0 if the list was empty. */
int coordlist_pop(CoordList *list, int *out_x, int *out_y);

/* Get the coordinate at index (0-based) without removing it.
 * Returns 1 on success, 0 if index is out of range. */
int coordlist_get(const CoordList *list, size_t index, int *out_x, int *out_y);

/* Number of coordinates currently stored. */
size_t coordlist_size(const CoordList *list);

/* Print all coordinates, one per line, e.g. "(1.000000, 2.000000)" */
void coordlist_print(const CoordList *list);

/* Free every node and reset the list to empty. Safe to call multiple times. */
void coordlist_destroy(CoordList *list);

#endif /* COORDLIST_H */
