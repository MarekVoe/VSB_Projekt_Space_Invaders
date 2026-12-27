#include "../include/vector2d.h"

Vector2D diff_vector(Vector2D* vec1, Vector2D* vec2) {
    Vector2D resultVector = {0.0f, 0.0f};
    resultVector.x = vec2->x - vec1->x;
    resultVector.y = vec2->y - vec1->y;
    return resultVector;
}

float calculate_angle(Vector2D* vector) {
    float resultAngle = atan2(vector->y, vector->x);
    resultAngle *= (180 / M_PI);
    return resultAngle;
}

float vector_length(Vector2D *vec) {
    // Udajne je x * x rychlejsi nez pow(x, 2); ?
    float xPow = vec->x * vec->x;
    float yPow = vec->y * vec->y;

    return sqrt(xPow + yPow);
}

Vector2D normalize_vector(Vector2D *vec) {
    Vector2D normalizedVec = {0.0f, 0.0f};
    float len = vector_length(vec);
    if (len <= 0) {
       return normalizedVec;
    }
    normalizedVec.x = (vec->x / vector_length(vec));
    normalizedVec.y = (vec->y / vector_length(vec));

    return normalizedVec;
}
