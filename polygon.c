// Polygon Tessellation
// Luis Antonio Santana Jr.
// Dr. Andrew Pounds, PhD
// CSC315: Intro to Computer Graphics
// Due: October 4, 2026
//
// An OpenGL keyboard and mouse program that lets the user click out a simple
// polygon and then view it as an outline, filled, split into triangles, or
// filled triangle-by-triangle (ear clipping).
//
//   Mouse:    right click  = add a vertex (rejected if its edge would cross
//                            an existing edge or it lands on a vertex)
//             left click   = close the polygon (last vertex -> first vertex)
//             middle click = clear everything and start over
//   Keyboard: l = outline            f = filled, NO tessellation
//             t = show triangles     p = filled after tessellation
//             q = quit

#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "linkedlist.h"
#include "mathlib.h"
#include "tessellate.h"

// Change this number to resize the window.
#define WINDOW_SIZE 800

// Which picture display() should draw once the polygon is closed.
//   MODE_OUTLINE     - just the polygon's edges and vertices
//   MODE_FILLED      - polygon filled with GL_POLYGON (no tessellation)
//   MODE_TRIANGLES   - the tessellation's triangles, drawn as outlines
//   MODE_TESSELLATED - polygon filled triangle by triangle
enum display_mode { MODE_OUTLINE, MODE_FILLED, MODE_TRIANGLES, MODE_TESSELLATED };

// These are defined in a global scope

GLubyte red, green, blue;
int COLORS_DEFINED;

// Setting up my containers
VERTEX_LIST   points;     // every vertex the user has clicked, in order
SEGMENT_LIST  segments;   // every edge that has been accepted so far
TRIANGLE_LIST triangles;  // the tessellation, filled in when the polygon closes

int polygon_closed;       // 1 once the closing edge has been added
int tessellated;          // 1 if tessellate() succeeded for this polygon
enum display_mode mode;   // what display() is currently drawing


// Specity the values to place and size the window on the screen

const int WINDOW_POSITION_X = 100;
const int WINDOW_POSITION_Y = 100;
const int WINDOW_MAX_X = WINDOW_SIZE;
const int WINDOW_MAX_Y = WINDOW_SIZE;

// Specify the coordinate ranges for the world coordinates in the 2D Frame

const float WORLD_COORDINATE_MIN_X = 0.0;
const float WORLD_COORDINATE_MAX_X = WINDOW_SIZE;
const float WORLD_COORDINATE_MIN_Y = 0.0;
const float WORLD_COORDINATE_MAX_Y = WINDOW_SIZE;


void myglutInit( int argc, char** argv )
{
    glutInit(&argc,argv);
    glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB); /* default, not needed */
    glutInitWindowSize(WINDOW_MAX_X,WINDOW_MAX_Y); /* set pixel window */
    glutInitWindowPosition(WINDOW_POSITION_X, WINDOW_POSITION_Y); /* place window top left on display */
    glutCreateWindow("Polygon Tesselation"); /* window title */
}


void myInit(void)
{

/* standard OpenGL attributes */

      glClearColor(1.0, 1.0, 1.0, 1.0); /* white background */
      glColor3f(1.0, 0.0, 0.0); /* draw in red */
      glPointSize(1.0);

      COLORS_DEFINED = 0;

/* set up viewing window with origin lower left */

      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      gluOrtho2D(WORLD_COORDINATE_MIN_X, WORLD_COORDINATE_MAX_X,
                 WORLD_COORDINATE_MIN_Y, WORLD_COORDINATE_MAX_Y);
      glMatrixMode(GL_MODELVIEW);

      // Initializing my lists
      vertex_list_init(&points);
      segment_list_init(&segments);
      triangle_list_init(&triangles);
      polygon_closed = 0;
      tessellated = 0;
      mode = MODE_OUTLINE;
}


// Drawing helpers. None of these flush; display() flushes once at the end.

void drawBox( double x, double y )
{
    glColor3ub( red, green, blue );

    glBegin(GL_POINTS);
        glVertex2d(x, y);
    glEnd();
}


void drawLine( double x1, double y1, double x2, double y2 )
{
    glColor3ub( red, green, blue );

    glBegin(GL_LINES);
        glVertex2d(x1, y1);
        glVertex2d(x2, y2);
    glEnd();
}


// The polygon's edges and vertices
void drawOutline( void )
{
    for (SEGMENT_TYPE_2D_NODE *s = segments.head; s; s = s->next) {
        drawLine(s->line.vertex1.x, s->line.vertex1.y,
                 s->line.vertex2.x, s->line.vertex2.y);
    }

    for (VERTEX_TYPE_2D_NODE *v = points.head; v; v = v->next) {
        drawBox(v->vertex.x, v->vertex.y);
    }
}


// 'f': the whole polygon in one GL_POLYGON. GL_POLYGON only fills convex
// shapes correctly, so a concave polygon will look wrong here. That is
// exactly what tessellation fixes.
void drawFilledPolygon( void )
{
    glColor3ub( red, green, blue );

    glBegin(GL_POLYGON);
        for (VERTEX_TYPE_2D_NODE *v = points.head; v; v = v->next) {
            glVertex2d(v->vertex.x, v->vertex.y);
        }
    glEnd();
}


// 't': each triangle as its own outline
void drawTriangleOutlines( void )
{
    glColor3ub( red, green, blue );

    for (TRIANGLE_TYPE_2D_NODE *t = triangles.head; t; t = t->next) {
        glBegin(GL_LINE_LOOP);
            glVertex2d(t->triangle.vertex1.x, t->triangle.vertex1.y);
            glVertex2d(t->triangle.vertex2.x, t->triangle.vertex2.y);
            glVertex2d(t->triangle.vertex3.x, t->triangle.vertex3.y);
        glEnd();
    }
}


// 'p': each triangle filled, which together cover the polygon exactly
void drawFilledTriangles( void )
{
    glColor3ub( red, green, blue );

    glBegin(GL_TRIANGLES);
        for (TRIANGLE_TYPE_2D_NODE *t = triangles.head; t; t = t->next) {
            glVertex2d(t->triangle.vertex1.x, t->triangle.vertex1.y);
            glVertex2d(t->triangle.vertex2.x, t->triangle.vertex2.y);
            glVertex2d(t->triangle.vertex3.x, t->triangle.vertex3.y);
        }
    glEnd();
}


// Console output for 't': areas in the order the triangles are drawn
void printTriangleAreas( void )
{
    double total = 0.0;
    int number = 1;

    printf("Triangle areas, in the order drawn:\n");
    for (TRIANGLE_TYPE_2D_NODE *t = triangles.head; t; t = t->next) {
        printf("  %d. %f\n", number++, t->area);
        total += t->area;
    }
    printf("  Total area: %f\n", total);
}


// display() redraws everything from the lists, so the picture is always
// in sync with the data (and survives the window being covered/exposed).
void display( void )
{
    glClear(GL_COLOR_BUFFER_BIT);  /* clear the window */

    if (!COLORS_DEFINED) {
       red   = 255;
       green = 0;
       blue  = 0;
    }

    // Fills and triangle edges go underneath...
    switch (mode) {
        case MODE_FILLED:      drawFilledPolygon();    break;
        case MODE_TRIANGLES:   drawTriangleOutlines(); break;
        case MODE_TESSELLATED: drawFilledTriangles();  break;
        case MODE_OUTLINE:     break;
    }

    // ...and the polygon's own outline always goes on top.
    drawOutline();

    glFlush();
}


void mouse( int button, int state, int mx, int my )
{
    if ( state != GLUT_DOWN ) return;

    double x = mx;
    double y = WINDOW_MAX_Y - my;

    // RIGHT CLICK: add a vertex (and the edge from the previous vertex)
    if ( button == GLUT_RIGHT_BUTTON )
    {
        if (polygon_closed) {
            printf("Polygon is already closed. Middle-click to start over.\n");
            return;
        }

        struct vertex_type_2D v = make_vertex(x, y, points.count == 0);

        // A polygon can't use the same corner twice
        if (vertex_list_contains(&points, v)) {
            printf("Point (%.0f, %.0f) rejected: a vertex already exists there.\n", x, y);
            return;
        }

        // Every vertex after the first adds an edge from the previous vertex
        if (points.count > 0) {
            struct segment_type_2D seg = make_segment(points.tail->vertex, v);

            if (segment_list_intersects(&segments, seg)) {
                printf("Point (%.0f, %.0f) rejected: its edge would intersect an existing edge.\n", x, y);
                return;
            }
            segment_list_append(&segments, seg);
        }

        vertex_list_append(&points, v);
        printf("Point (%.0f, %.0f) accepted.\n", x, y);
        glutPostRedisplay();
    }

    // LEFT CLICK: close the polygon (last vertex -> first vertex)
    if ( button == GLUT_LEFT_BUTTON )
    {
        if (polygon_closed) {
            printf("Polygon is already closed.\n");
            return;
        }
        if (points.count < 3) {
            printf("Need at least 3 vertices to close a polygon.\n");
            return;
        }

        struct segment_type_2D closing = make_segment(points.tail->vertex,
                                                      points.head->vertex);

        if (segment_list_intersects(&segments, closing)) {
            printf("Cannot close: the closing edge would intersect an existing edge.\n");
            return;
        }

        printf("Closing Polygon\n");
        segment_list_append(&segments, closing);
        polygon_closed = 1;
        mode = MODE_OUTLINE;

        // Tessellate once, right now. 't' and 'p' just display the result.
        triangle_list_destroy(&triangles);
        tessellated = tessellate(&points, &triangles);

        if (tessellated) {
            printf("Tessellated into %zu triangles.\n", triangles.count);
        } else {
            triangle_list_destroy(&triangles);
            printf("Tessellation failed, so 't' and 'p' are unavailable.\n");
        }

        printf("Keys: l = outline, f = filled, t = triangles, p = filled triangles, q = quit\n");
        glutPostRedisplay();
    }

    // MIDDLE CLICK: reset everything
    if ( button == GLUT_MIDDLE_BUTTON )
    {
        printf("Resetting\n");
        vertex_list_destroy(&points);
        segment_list_destroy(&segments);
        triangle_list_destroy(&triangles);
        polygon_closed = 0;
        tessellated = 0;
        mode = MODE_OUTLINE;
        glutPostRedisplay();
    }
}


// Prints a reason and returns 0 if the requested view isn't available yet
int viewAvailable( int needsTriangles )
{
    if (!polygon_closed) {
        printf("Finish the polygon first (left click to close it).\n");
        return 0;
    }
    if (needsTriangles && !tessellated) {
        printf("No tessellation is available for this polygon.\n");
        return 0;
    }
    return 1;
}


void keyboard( unsigned char key, int x, int y )
{
    (void)x; (void)y;   // required by GLUT's signature, not used

    switch (key) {
        case 'q': case 'Q':
            vertex_list_destroy(&points);
            segment_list_destroy(&segments);
            triangle_list_destroy(&triangles);
            exit(0);

        case 'l': case 'L':          // back to the outline
            if (viewAvailable(0)) {
                mode = MODE_OUTLINE;
                glutPostRedisplay();
            }
            break;

        case 'f': case 'F':          // filled, no tessellation
            if (viewAvailable(0)) {
                mode = MODE_FILLED;
                glutPostRedisplay();
            }
            break;

        case 't': case 'T':          // the triangles, plus their areas on the console
            if (viewAvailable(1)) {
                mode = MODE_TRIANGLES;
                printTriangleAreas();
                glutPostRedisplay();
            }
            break;

        case 'p': case 'P':          // filled, after tessellation
            if (viewAvailable(1)) {
                mode = MODE_TESSELLATED;
                glutPostRedisplay();
            }
            break;
    }
}


int main(int argc, char** argv)
{

    myglutInit(argc,argv); /* Set up Window */
    myInit(); /* set attributes */

    // Now start the standard OpenGL glut callbacks //

    glutMouseFunc(mouse);  /* Define Mouse Handler */
    glutKeyboardFunc(keyboard); /* Define Keyboard Handler */
    glutDisplayFunc(display); /* Display callback invoked when window opened */
    glutMainLoop(); /* enter event loop */

    return 0;
}
