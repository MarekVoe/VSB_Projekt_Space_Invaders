#ifndef VECTOR2D_HEADER_H
#define VECTOR2D_HEADER_H
#define PI 3.14159265358979323846
#include <math.h>

typedef struct {
    float x;
    float y;
} Vector2D;

Vector2D diff_vector(Vector2D* vec1, Vector2D* vec2);
float calculate_angle(Vector2D* vector);
Vector2D add_vector(Vector2D* vec1, Vector2D* vec2);
float vector_length(Vector2D *vec);
Vector2D normalize_vector(Vector2D *vec);


#endif