#include <stdio.h>
#include <stdlib.h>
#include "linkedlist.h"
#include "mathlib.h"


/*  VERTEX LIST                                                       */
void vertex_list_init(VERTEX_LIST *list)
{
    list->head  = NULL;
    list->tail  = NULL;
    list->count = 0;
}

int vertex_list_append(VERTEX_LIST *list, struct vertex_type_2D v)
{
    VERTEX_TYPE_2D_NODE *node = malloc(sizeof *node);
    if (!node) return 0;

    node->vertex = v;
    node->next   = NULL;

    if (list->tail) list->tail->next = node;
    else            list->head = node;

    list->tail = node;
    list->count++;
    return 1;
}

int vertex_list_get(const VERTEX_LIST *list, size_t index, struct vertex_type_2D *out)
{
    if (index >= list->count) return 0;

    const VERTEX_TYPE_2D_NODE *cur = list->head;
    for (size_t i = 0; i < index; i++) cur = cur->next;

    if (out) *out = cur->vertex;
    return 1;
}

void vertex_list_print(const VERTEX_LIST *list)
{
    for (const VERTEX_TYPE_2D_NODE *cur = list->head; cur; cur = cur->next) {
        print_vertex(cur->vertex);
        printf("\n");
    }
}

int vertex_list_contains(const VERTEX_LIST *list, struct vertex_type_2D v)
{
    for (const VERTEX_TYPE_2D_NODE *cur = list->head; cur; cur = cur->next) {
        if (vertices_equal(cur->vertex, v)) return 1;
    }
    return 0;
}

void vertex_list_destroy(VERTEX_LIST *list)
{
    VERTEX_TYPE_2D_NODE *cur = list->head;
    while (cur) {
        VERTEX_TYPE_2D_NODE *next = cur->next;
        free(cur);
        cur = next;
    }
    list->head  = NULL;
    list->tail  = NULL;
    list->count = 0;
}

/*  SEGMENT LIST                                                      */
void segment_list_init(SEGMENT_LIST *list)
{
    list->head  = NULL;
    list->tail  = NULL;
    list->count = 0;
}

int segment_list_append(SEGMENT_LIST *list, struct segment_type_2D s)
{
    SEGMENT_TYPE_2D_NODE *node = malloc(sizeof *node);
    if (!node) return 0;

    node->line = s;
    node->next = NULL;

    if (list->tail) list->tail->next = node;
    else            list->head = node;

    list->tail = node;
    list->count++;
    return 1;
}

int segment_list_get(const SEGMENT_LIST *list, size_t index, struct segment_type_2D *out)
{
    if (index >= list->count) return 0;

    const SEGMENT_TYPE_2D_NODE *cur = list->head;
    for (size_t i = 0; i < index; i++) cur = cur->next;

    if (out) *out = cur->line;
    return 1;
}

void segment_list_print(const SEGMENT_LIST *list)
{
    for (const SEGMENT_TYPE_2D_NODE *cur = list->head; cur; cur = cur->next)
        print_segment(cur->line);
}

void segment_list_destroy(SEGMENT_LIST *list)
{
    SEGMENT_TYPE_2D_NODE *cur = list->head;
    while (cur) {
        SEGMENT_TYPE_2D_NODE *next = cur->next;
        free(cur);
        cur = next;
    }
    list->head  = NULL;
    list->tail  = NULL;
    list->count = 0;
}

int segment_list_intersects(const SEGMENT_LIST *list, struct segment_type_2D candidate)
{
    for (const SEGMENT_TYPE_2D_NODE *cur = list->head; cur; cur = cur->next) {
        if (segments_intersect(candidate, cur->line)) return 1;
    }
    return 0;
}

/*  TRIANGLE LIST                                                     */
void triangle_list_init(TRIANGLE_LIST *list)
{
    list->head  = NULL;
    list->tail  = NULL;
    list->count = 0;
}

int triangle_list_append(TRIANGLE_LIST *list, struct triangle_type_2D t)
{
    TRIANGLE_TYPE_2D_NODE *node = malloc(sizeof *node);
    if (!node) return 0;

    node->triangle = t;
    node->area     = triangle_area(t);
    node->next     = NULL;

    if (list->tail) list->tail->next = node;
    else            list->head = node;

    list->tail = node;
    list->count++;
    return 1;
}

int triangle_list_get(const TRIANGLE_LIST *list, size_t index, struct triangle_type_2D *out)
{
    if (index >= list->count) return 0;

    const TRIANGLE_TYPE_2D_NODE *cur = list->head;
    for (size_t i = 0; i < index; i++) cur = cur->next;

    if (out) *out = cur->triangle;
    return 1;
}

void triangle_list_print(const TRIANGLE_LIST *list)
{
    for (const TRIANGLE_TYPE_2D_NODE *cur = list->head; cur; cur = cur->next) {
        print_vertex(cur->triangle.vertex1); printf(" ");
        print_vertex(cur->triangle.vertex2); printf(" ");
        print_vertex(cur->triangle.vertex3);
        printf("  area = %f\n", cur->area);
    }
}

void triangle_list_destroy(TRIANGLE_LIST *list)
{
    TRIANGLE_TYPE_2D_NODE *cur = list->head;
    while (cur) {
        TRIANGLE_TYPE_2D_NODE *next = cur->next;
        free(cur);
        cur = next;
    }
    list->head  = NULL;
    list->tail  = NULL;
    list->count = 0;
}
