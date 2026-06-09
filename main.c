#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "canvas.h"
#include "editor.h"

// Access the color formatting flag in canvas.c
extern int use_color_formatting;

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
void enable_ansi(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#else
void enable_ansi(void) {}
#endif

// Safe input routine to fetch bounded integers and prevent invalid inputs from crashing/looping
int get_integer(const char* prompt, int min_val, int max_val) {
    char buffer[256];
    int val;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            continue;
        }
        // Remove trailing newline character
        buffer[strcspn(buffer, "\r\n")] = '\0';

        // Check if parsing succeeded
        if (sscanf(buffer, "%d", &val) == 1) {
            if (val >= min_val && val <= max_val) {
                return val;
            } else {
                if (use_color_formatting) {
                    printf("\033[1;31mError: Value must be between %d and %d.\033[0m\n", min_val, max_val);
                } else {
                    printf("Error: Value must be between %d and %d.\n", min_val, max_val);
                }
            }
        } else {
            if (use_color_formatting) {
                printf("\033[1;31mError: Invalid number format.\033[0m\n");
            } else {
                printf("Error: Invalid number format.\n");
            }
        }
    }
}

void print_active_shapes(void) {
    if (use_color_formatting) {
        printf("\033[1m=== Active Objects (%d/%d) ===\033[0m\n", shape_count, MAX_SHAPES);
    } else {
        printf("=== Active Objects (%d/%d) ===\n", shape_count, MAX_SHAPES);
    }
    
    if (shape_count == 0) {
        printf("  (no objects drawn yet)\n");
        return;
    }
    
    printf(" %-5s | %-12s | %-35s\n", "ID", "Shape Type", "Parameters");
    printf("-------+--------------+--------------------------------------\n");
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        char params[128];
        switch (s.type) {
            case SHAPE_LINE:
                sprintf(params, "(%d, %d) to (%d, %d)", s.data.line.x1, s.data.line.y1, s.data.line.x2, s.data.line.y2);
                if (use_color_formatting) {
                    printf("  \033[36m%-4d\033[0m | %-12s | %-35s\n", s.id, "Line", params);
                } else {
                    printf("  %-4d | %-12s | %-35s\n", s.id, "Line", params);
                }
                break;
            case SHAPE_RECTANGLE:
                sprintf(params, "Top-Left (%d, %d), Size %dx%d", s.data.rect.x, s.data.rect.y, s.data.rect.w, s.data.rect.h);
                if (use_color_formatting) {
                    printf("  \033[36m%-4d\033[0m | %-12s | %-35s\n", s.id, "Rectangle", params);
                } else {
                    printf("  %-4d | %-12s | %-35s\n", s.id, "Rectangle", params);
                }
                break;
            case SHAPE_CIRCLE:
                sprintf(params, "Center (%d, %d), Radius %d", s.data.circle.cx, s.data.circle.cy, s.data.circle.r);
                if (use_color_formatting) {
                    printf("  \033[36m%-4d\033[0m | %-12s | %-35s\n", s.id, "Circle", params);
                } else {
                    printf("  %-4d | %-12s | %-35s\n", s.id, "Circle", params);
                }
                break;
            case SHAPE_TRIANGLE:
                sprintf(params, "(%d, %d), (%d, %d), (%d, %d)",
                        s.data.triangle.x1, s.data.triangle.y1,
                        s.data.triangle.x2, s.data.triangle.y2,
                        s.data.triangle.x3, s.data.triangle.y3);
                if (use_color_formatting) {
                    printf("  \033[36m%-4d\033[0m | %-12s | %-35s\n", s.id, "Triangle", params);
                } else {
                    printf("  %-4d | %-12s | %-35s\n", s.id, "Triangle", params);
                }
                break;
        }
    }
}

void modify_shape_flow(void) {
    if (shape_count == 0) {
        printf("No objects to modify!\n");
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    int id = get_integer("Enter Shape ID to modify (or 0 to cancel): ", 0, 9999);
    if (id == 0) return;

    Shape* s = get_shape_by_id(id);
    if (s == NULL) {
        if (use_color_formatting) {
            printf("\033[1;31mError: Shape with ID %d not found.\033[0m\n", id);
        } else {
            printf("Error: Shape with ID %d not found.\n", id);
        }
        printf("Press Enter to continue...");
        getchar();
        return;
    }

    Shape updated = *s;
    printf("\nModifying shape ID %d (%s):\n", id,
           updated.type == SHAPE_LINE ? "Line" :
           updated.type == SHAPE_RECTANGLE ? "Rectangle" :
           updated.type == SHAPE_CIRCLE ? "Circle" : "Triangle");

    switch (updated.type) {
        case SHAPE_LINE:
            printf("Current coords: (%d, %d) to (%d, %d)\n", updated.data.line.x1, updated.data.line.y1, updated.data.line.x2, updated.data.line.y2);
            updated.data.line.x1 = get_integer("Enter new X1 (0-59): ", 0, WIDTH - 1);
            updated.data.line.y1 = get_integer("Enter new Y1 (0-19): ", 0, HEIGHT - 1);
            updated.data.line.x2 = get_integer("Enter new X2 (0-59): ", 0, WIDTH - 1);
            updated.data.line.y2 = get_integer("Enter new Y2 (0-19): ", 0, HEIGHT - 1);
            break;
        case SHAPE_RECTANGLE:
            printf("Current: Top-Left (%d, %d), Size %dx%d\n", updated.data.rect.x, updated.data.rect.y, updated.data.rect.w, updated.data.rect.h);
            updated.data.rect.x = get_integer("Enter new Top-Left X (0-59): ", 0, WIDTH - 1);
            updated.data.rect.y = get_integer("Enter new Top-Left Y (0-19): ", 0, HEIGHT - 1);
            updated.data.rect.w = get_integer("Enter new Width (1-60): ", 1, WIDTH);
            updated.data.rect.h = get_integer("Enter new Height (1-20): ", 1, HEIGHT);
            break;
        case SHAPE_CIRCLE:
            printf("Current: Center (%d, %d), Radius %d\n", updated.data.circle.cx, updated.data.circle.cy, updated.data.circle.r);
            updated.data.circle.cx = get_integer("Enter new Center X (0-59): ", 0, WIDTH - 1);
            updated.data.circle.cy = get_integer("Enter new Center Y (0-19): ", 0, HEIGHT - 1);
            updated.data.circle.r = get_integer("Enter new Radius (0-30): ", 0, 30);
            break;
        case SHAPE_TRIANGLE:
            printf("Current: Vertex 1 (%d, %d), Vertex 2 (%d, %d), Vertex 3 (%d, %d)\n",
                   updated.data.triangle.x1, updated.data.triangle.y1,
                   updated.data.triangle.x2, updated.data.triangle.y2,
                   updated.data.triangle.x3, updated.data.triangle.y3);
            updated.data.triangle.x1 = get_integer("Enter new Vertex 1 X (0-59): ", 0, WIDTH - 1);
            updated.data.triangle.y1 = get_integer("Enter new Vertex 1 Y (0-19): ", 0, HEIGHT - 1);
            updated.data.triangle.x2 = get_integer("Enter new Vertex 2 X (0-59): ", 0, WIDTH - 1);
            updated.data.triangle.y2 = get_integer("Enter new Vertex 2 Y (0-19): ", 0, HEIGHT - 1);
            updated.data.triangle.x3 = get_integer("Enter new Vertex 3 X (0-59): ", 0, WIDTH - 1);
            updated.data.triangle.y3 = get_integer("Enter new Vertex 3 Y (0-19): ", 0, HEIGHT - 1);
            break;
    }

    modify_shape(id, updated);
    printf("Shape ID %d modified successfully!\n", id);
    printf("Press Enter to continue...");
    getchar();
}

void show_help_guide(void) {
    if (use_color_formatting) {
        printf("\033[1;33m=== 2D Graphics Editor Help Guide ===\033[0m\n");
    } else {
        printf("=== 2D Graphics Editor Help Guide ===\n");
    }
    printf("This program lets you draw geometric shapes onto a grid of %d columns x %d rows.\n", WIDTH, HEIGHT);
    printf("- The grid uses coordinate labels on top, bottom, and sides for easy positioning.\n");
    printf("- The top-left corner is coordinate (0, 0).\n");
    printf("- The bottom-right corner is coordinate (%d, %d).\n\n", WIDTH - 1, HEIGHT - 1);
    printf("Drawing details:\n");
    printf("  - Line: Drawn using Bresenham's algorithm connecting points (x1, y1) to (x2, y2).\n");
    printf("  - Rectangle: Defined by top-left (x, y), Width, and Height.\n");
    printf("  - Circle: Drawn using Midpoint Circle algorithm centered at (cx, cy) with radius 'r'.\n");
    printf("  - Triangle: Outline defined by three coordinate vertices.\n\n");
    printf("Operations:\n");
    printf("  - Add: Appends a shape to the active list and renders it on the canvas.\n");
    printf("  - Delete: Removes a shape from the list by its ID, removing it from the canvas.\n");
    printf("  - Modify: Adjusts the coordinates/dimensions of a shape dynamically by ID.\n");
    printf("\nPress Enter to return to the editor...");
    getchar();
}

int main(void) {
    enable_ansi();
    clear_all_shapes(); // Initializes canvas and shape database

    while (1) {
        // Clear terminal cursor positioning
        if (use_color_formatting) {
            printf("\033[H\033[J");
        } else {
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
        }

        printf("============================================================\n");
        if (use_color_formatting) {
            printf("            \033[1;35m2D CHARACTER CANVAS GRAPHICS EDITOR\033[0m\n");
        } else {
            printf("            2D CHARACTER CANVAS GRAPHICS EDITOR\n");
        }
        printf("============================================================\n\n");

        display_canvas();
        printf("\n");
        print_active_shapes();
        printf("\n");

        printf("Menu Options:\n");
        printf("  [1] Add a shape\n");
        printf("  [2] Delete a shape\n");
        printf("  [3] Modify a shape\n");
        printf("  [4] Clear all shapes\n");
        printf("  [5] Toggle color formatting (%s)\n", use_color_formatting ? "ON" : "OFF");
        printf("  [6] Help / Guide\n");
        printf("  [7] Exit\n\n");

        int choice = get_integer("Enter your choice: ", 1, 7);
        if (choice == 7) {
            printf("\nExiting Graphics Editor. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1: {
                printf("\nSelect Shape to Add:\n");
                printf("  [1] Line\n");
                printf("  [2] Rectangle\n");
                printf("  [3] Circle\n");
                printf("  [4] Triangle\n");
                printf("  [5] Cancel\n\n");
                int shape_choice = get_integer("Enter shape choice: ", 1, 5);
                if (shape_choice == 5) break;

                Shape new_shape;
                if (shape_choice == 1) {
                    new_shape.type = SHAPE_LINE;
                    printf("\nCreating a Line:\n");
                    new_shape.data.line.x1 = get_integer("Enter X1 (0-59): ", 0, WIDTH - 1);
                    new_shape.data.line.y1 = get_integer("Enter Y1 (0-19): ", 0, HEIGHT - 1);
                    new_shape.data.line.x2 = get_integer("Enter X2 (0-59): ", 0, WIDTH - 1);
                    new_shape.data.line.y2 = get_integer("Enter Y2 (0-19): ", 0, HEIGHT - 1);
                } else if (shape_choice == 2) {
                    new_shape.type = SHAPE_RECTANGLE;
                    printf("\nCreating a Rectangle:\n");
                    new_shape.data.rect.x = get_integer("Enter Top-Left X (0-59): ", 0, WIDTH - 1);
                    new_shape.data.rect.y = get_integer("Enter Top-Left Y (0-19): ", 0, HEIGHT - 1);
                    new_shape.data.rect.w = get_integer("Enter Width (1-60): ", 1, WIDTH);
                    new_shape.data.rect.h = get_integer("Enter Height (1-20): ", 1, HEIGHT);
                } else if (shape_choice == 3) {
                    new_shape.type = SHAPE_CIRCLE;
                    printf("\nCreating a Circle:\n");
                    new_shape.data.circle.cx = get_integer("Enter Center X (0-59): ", 0, WIDTH - 1);
                    new_shape.data.circle.cy = get_integer("Enter Center Y (0-19): ", 0, HEIGHT - 1);
                    new_shape.data.circle.r = get_integer("Enter Radius (0-30): ", 0, 30);
                } else if (shape_choice == 4) {
                    new_shape.type = SHAPE_TRIANGLE;
                    printf("\nCreating a Triangle:\n");
                    new_shape.data.triangle.x1 = get_integer("Enter Vertex 1 X (0-59): ", 0, WIDTH - 1);
                    new_shape.data.triangle.y1 = get_integer("Enter Vertex 1 Y (0-19): ", 0, HEIGHT - 1);
                    new_shape.data.triangle.x2 = get_integer("Enter Vertex 2 X (0-59): ", 0, WIDTH - 1);
                    new_shape.data.triangle.y2 = get_integer("Enter Vertex 2 Y (0-19): ", 0, HEIGHT - 1);
                    new_shape.data.triangle.x3 = get_integer("Enter Vertex 3 X (0-59): ", 0, WIDTH - 1);
                    new_shape.data.triangle.y3 = get_integer("Enter Vertex 3 Y (0-19): ", 0, HEIGHT - 1);
                }

                int id = add_shape(new_shape);
                if (id > 0) {
                    printf("\nShape added successfully with ID: %d\n", id);
                } else {
                    printf("\nError: Could not add shape (capacity full).\n");
                }
                printf("Press Enter to continue...");
                getchar();
                break;
            }
            case 2: {
                if (shape_count == 0) {
                    printf("\nNo shapes to delete.\n");
                    printf("Press Enter to continue...");
                    getchar();
                    break;
                }
                int delete_id = get_integer("\nEnter Shape ID to delete (or 0 to cancel): ", 0, 9999);
                if (delete_id == 0) break;
                
                if (delete_shape(delete_id)) {
                    printf("Shape ID %d deleted successfully.\n", delete_id);
                } else {
                    printf("Error: Shape ID %d not found.\n", delete_id);
                }
                printf("Press Enter to continue...");
                getchar();
                break;
            }
            case 3:
                modify_shape_flow();
                break;
            case 4:
                clear_all_shapes();
                printf("\nCanvas cleared successfully.\n");
                printf("Press Enter to continue...");
                getchar();
                break;
            case 5:
                use_color_formatting = !use_color_formatting;
                break;
            case 6:
                show_help_guide();
                break;
        }
    }
    return 0;
}
