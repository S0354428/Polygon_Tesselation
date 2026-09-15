#include <stdio.h>
#include <stdlib.h>
#include "coordlist.h"

void coordlist_init(CoordList *list) {
    list->head = NULL;
    list->count = 0;
}

int coordlist_push(CoordList *list, int x, int y) {
    Coord *node = malloc(sizeof(Coord));
    if (!node) return 0;

    node->x = x;
    node->y = y;
    node->next = list->head;
    list->head = node;
    list->count++;
    return 1;
}

int coordlist_append(CoordList *list, int x, int y) {
    Coord *node = malloc(sizeof(Coord));
    if (!node) return 0;

    node->x = x;
    node->y = y;
    node->next = NULL;

    if (!list->head) {
        list->head = node;
    } else {
        Coord *cur = list->head;
        while (cur->next) {
            cur = cur->next;
        }
        cur->next = node;
    }
    list->count++;
    return 1;
}

int coordlist_pop(CoordList *list, int *out_x, int *out_y) {
    if (!list->head) return 0;

    Coord *node = list->head;
    if (out_x) *out_x = node->x;
    if (out_y) *out_y = node->y;

    list->head = node->next;
    free(node);
    list->count--;
    return 1;
}

int coordlist_get(const CoordList *list, size_t index, int *out_x, int *out_y) {
    if (index >= list->count) return 0;

    Coord *cur = list->head;
    for (size_t i = 0; i < index; i++) {
        cur = cur->next;
    }
    if (out_x) *out_x = cur->x;
    if (out_y) *out_y = cur->y;
    return 1;
}

size_t coordlist_size(const CoordList *list) {
    return list->count;
}

void coordlist_print(const CoordList *list) {
    Coord *cur = list->head;
    while (cur) {
        printf("(%d, %d)\n", cur->x, cur->y);
        cur = cur->next;
    }
}

void coordlist_destroy(CoordList *list) {
    Coord *cur = list->head;
    while (cur) {
        Coord *next = cur->next;
        free(cur);
        cur = next;
    }
    list->head = NULL;
    list->count = 0;
}
