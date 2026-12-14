#include "../include/vector2d.h"

Vector2D diff_vector(Vector2D* vec1, Vector2D* vec2) {
    Vector2D resultVector = {0.0f, 0.0f};
    resultVector.x = vec2->x - vec1->x;
    resultVector.y = vec2->y - vec1->y;
    return resultVector;
}

float calculate_angle(Vector2D* vector) {
    float resultAngle = atan2(vector->y, vector->x);
    resultAngle *= (180 / PI);
    return resultAngle;
}

float vector_length(Vector2D *vec) {
    float xPow = pow(vec->x, 2);
    float yPow = pow(vec->y, 2);

    return sqrt(xPow + yPow);
}

Vector2D normalize_vector(Vector2D *vec) {
    Vector2D normalizedVec = {0.0f, 0.0f};
    normalizedVec.x = (vec->x / vector_length(vec));
    normalizedVec.y = (vec->y / vector_length(vec));

    return normalizedVec;
}