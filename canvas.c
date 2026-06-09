#include "canvas.h"
#include <stdio.h>
#include <stdlib.h>

// The 2D array canvas
static char canvas[HEIGHT][WIDTH];

// External visibility flag for color control, set in main.c
int use_color_formatting = 1;

void clear_canvas(void) {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            canvas[r][c] = '_';
        }
    }
}

void draw_pixel(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = '*';
    }
}

void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        draw_pixel(x1, y1);
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_rectangle(int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    
    // Draw top and bottom edges
    for (int i = 0; i < w; i++) {
        draw_pixel(x + i, y);
        draw_pixel(x + i, y + h - 1);
    }
    // Draw left and right edges
    for (int i = 0; i < h; i++) {
        draw_pixel(x, y + i);
        draw_pixel(x + w - 1, y + i);
    }
}

static void draw_circle_points(int cx, int cy, int x, int y) {
    draw_pixel(cx + x, cy + y);
    draw_pixel(cx - x, cy + y);
    draw_pixel(cx + x, cy - y);
    draw_pixel(cx - x, cy - y);
    draw_pixel(cx + y, cy + x);
    draw_pixel(cx - y, cy + x);
    draw_pixel(cx + y, cy - x);
    draw_pixel(cx - y, cy - x);
}

void draw_circle(int cx, int cy, int r) {
    if (r < 0) return;
    if (r == 0) {
        draw_pixel(cx, cy);
        return;
    }
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    draw_circle_points(cx, cy, x, y);
    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        draw_circle_points(cx, cy, x, y);
    }
}

void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(x1, y1, x2, y2);
    draw_line(x2, y2, x3, y3);
    draw_line(x3, y3, x1, y1);
}

void display_canvas(void) {
    // Print tens row
    printf("    ");
    for (int i = 0; i < WIDTH; i++) {
        if (i % 10 == 0) {
            printf("%d", i / 10);
        } else {
            printf(" ");
        }
    }
    printf("\n");

    // Print units row
    printf("    ");
    for (int i = 0; i < WIDTH; i++) {
        printf("%d", i % 10);
    }
    printf("\n");

    // Print top border line
    printf("   +");
    for (int i = 0; i < WIDTH; i++) printf("-");
    printf("+\n");

    // Print canvas rows with side border index
    for (int r = 0; r < HEIGHT; r++) {
        printf("%02d |", r);
        for (int c = 0; c < WIDTH; c++) {
            if (canvas[r][c] == '*') {
                if (use_color_formatting) {
                    printf("\033[1;36m*\033[0m"); // Cyan Bold Asterisk
                } else {
                    printf("*");
                }
            } else {
                if (use_color_formatting) {
                    printf("\033[90m_\033[0m");  // Grey Underscore
                } else {
                    printf("_");
                }
            }
        }
        printf("| %02d\n", r);
    }

    // Print bottom border line
    printf("   +");
    for (int i = 0; i < WIDTH; i++) printf("-");
    printf("+\n");

    // Print bottom units row
    printf("    ");
    for (int i = 0; i < WIDTH; i++) {
        printf("%d", i % 10);
    }
    printf("\n");
}
