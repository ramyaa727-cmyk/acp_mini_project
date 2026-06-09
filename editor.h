#ifndef EDITOR_H
#define EDITOR_H

#include "types.h"

#define MAX_SHAPES 100

// Array containing all created shapes
extern Shape shapes[MAX_SHAPES];
extern int shape_count;

// Adds a shape to the editor list
int add_shape(Shape s);

// Deletes a shape by its unique ID
int delete_shape(int id);

// Modifies a shape by its unique ID
int modify_shape(int id, Shape s);

// Clears all shapes in the list
void clear_all_shapes(void);

// Triggers canvas clearing and redraws all shapes
void redraw_all_shapes(void);

// Retrieves a pointer to a shape by ID, returns NULL if not found
Shape* get_shape_by_id(int id);

#endif // EDITOR_H
