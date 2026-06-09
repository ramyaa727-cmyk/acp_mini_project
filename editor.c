#include "editor.h"
#include "canvas.h"
#include <stddef.h>

Shape shapes[MAX_SHAPES];
int shape_count = 0;
static int next_id = 1;

int add_shape(Shape s) {
    if (shape_count >= MAX_SHAPES) {
        return 0; // Canvas shape capacity full
    }
    s.id = next_id++;
    shapes[shape_count++] = s;
    redraw_all_shapes();
    return s.id;
}

int delete_shape(int id) {
    int found_idx = -1;
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == id) {
            found_idx = i;
            break;
        }
    }
    if (found_idx == -1) {
        return 0; // Shape with specified ID not found
    }
    // Shift subsequent elements left
    for (int i = found_idx; i < shape_count - 1; i++) {
        shapes[i] = shapes[i + 1];
    }
    shape_count--;
    redraw_all_shapes();
    return 1; // Success
}

int modify_shape(int id, Shape s) {
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == id) {
            s.id = id; // Maintain the same ID
            shapes[i] = s;
            redraw_all_shapes();
            return 1; // Success
        }
    }
    return 0; // Shape with specified ID not found
}

void clear_all_shapes(void) {
    shape_count = 0;
    // We do not reset next_id to avoid ID collisions in running sessions
    redraw_all_shapes();
}

void redraw_all_shapes(void) {
    clear_canvas();
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        switch (s.type) {
            case SHAPE_LINE:
                draw_line(s.data.line.x1, s.data.line.y1, s.data.line.x2, s.data.line.y2);
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(s.data.rect.x, s.data.rect.y, s.data.rect.w, s.data.rect.h);
                break;
            case SHAPE_CIRCLE:
                draw_circle(s.data.circle.cx, s.data.circle.cy, s.data.circle.r);
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(s.data.triangle.x1, s.data.triangle.y1,
                              s.data.triangle.x2, s.data.triangle.y2,
                              s.data.triangle.x3, s.data.triangle.y3);
                break;
        }
    }
}

Shape* get_shape_by_id(int id) {
    for (int i = 0; i < shape_count; i++) {
        if (shapes[i].id == id) {
            return &shapes[i];
        }
    }
    return NULL;
}
