#ifndef CANVAS_H
#define CANVAS_H

#define WIDTH 60
#define HEIGHT 20

// Clears the canvas with underscore '_'
void clear_canvas(void);

// Draws a single pixel '*' at (x, y) if within bounds
void draw_pixel(int x, int y);

// Draws a line using Bresenham's Line Algorithm
void draw_line(int x1, int y1, int x2, int y2);

// Draws a rectangle outline (top-left x, y, width, height)
void draw_rectangle(int x, int y, int w, int h);

// Draws a circle using Midpoint Circle Algorithm
void draw_circle(int cx, int cy, int r);

// Draws a triangle outline with three vertices
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3);

// Displays the current canvas layout with border/coordinate labels
void display_canvas(void);

#endif // CANVAS_H
