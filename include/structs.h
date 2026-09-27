#ifndef STRUCTS
#define STRUCTS

/*  Basic geometry types                                               */

struct vertex_type_2D{
    double x;
    double y;
    double w;             /* homogeneous coordinate, use 1.0 for a normal point */
    int initial_point;    /* 1 if this is the first vertex of the polygon */
};

struct segment_type_2D{
    struct vertex_type_2D vertex1;
    struct vertex_type_2D vertex2;
};

struct triangle_type_2D{
    struct vertex_type_2D vertex1;
    struct vertex_type_2D vertex2;
    struct vertex_type_2D vertex3;
};

/*  Linked list nodes                                                  */
typedef struct segment_type_2D_node{
    struct segment_type_2D line;
    struct segment_type_2D_node* next; //Points to next node in structure
}SEGMENT_TYPE_2D_NODE ;

typedef struct vertex_type_2D_node{
    struct vertex_type_2D vertex;
    struct vertex_type_2D_node* next;  //Points to next node in structure
}VERTEX_TYPE_2D_NODE ;

typedef struct triangle_type_2D_node{
    struct triangle_type_2D triangle;
    double area;
    struct triangle_type_2D_node* next;//Points to next node in structure
}TRIANGLE_TYPE_2D_NODE;

/* Constructors: build a struct in one line instead of filling fields by hand */
struct vertex_type_2D   make_vertex(double x, double y, int initial_point);
struct segment_type_2D  make_segment(struct vertex_type_2D v1, struct vertex_type_2D v2);
struct triangle_type_2D make_triangle(struct vertex_type_2D v1,
                                      struct vertex_type_2D v2,
                                      struct vertex_type_2D v3);

/* Debug printing */
void print_vertex(struct vertex_type_2D v);
void print_segment(struct segment_type_2D s);

#endif
