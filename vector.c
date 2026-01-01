#include "vector.h" 
#include <math.h>   
#include <stdio.h>  
#include <stdlib.h> 

// add two vectors by summing their corresponding components
Vec3 add(Vec3 v1, Vec3 v2) {
    return (Vec3){v1.x + v2.x, 
                  v1.y + v2.y, 
                  v1.z + v2.z}; 
}

// subtract one vector from another by subtracting their corresponding components
Vec3 subtract(Vec3 v1, Vec3 v2) {
    return (Vec3){v1.x - v2.x, 
                  v1.y - v2.y, 
                  v1.z - v2.z}; 
}

// multiply each component of a vector by a scalar value
Vec3 scalarMultiply(float s, Vec3 v) {
    return (Vec3){s * v.x, 
                  s * v.y, 
                  s * v.z}; 
}

// divide each component of a vector by a scalar value
Vec3 scalarDivide(Vec3 v, float d) {
    if (d == 0) {
        fprintf(stderr, "Error: Division by zero in scalarDivide.\n"); 
        exit(EXIT_FAILURE); 
    }
    return (Vec3){v.x / d, 
                  v.y / d, 
                  v.z / d}; 
}

// normalize a vector to make its length equal to 1
// if the vector has zero length, return a zero vector to avoid division by zero
Vec3 normalize(Vec3 v) {
    float v_length = length(v); 
    return v_length > 0 ? scalarDivide(v, v_length) : (Vec3){0, 0, 0}; 
}

// calculate the dot product of two vectors
// the result is a scaler representing the cosine of the angle between the two vectors
float dot(Vec3 v1, Vec3 v2) {
    return v1.x * v2.x + 
           v1.y * v2.y + 
           v1.z * v2.z; 
}

// calculate the length squared of a vector, which is the dot product of the vector with itself
// this avoids using the square root and is faster in calculations where exact length isn't needed
float length2(Vec3 v) {
    return dot(v, v); 
}

// calculate the length (or magnitude) of a vector
// this gives the distance of the vector from the origin
float length(Vec3 v) {
    return sqrt(length2(v)); 
}

// calculate the squared distance between two vectors
// this finds the length squared of the difference vector, avoiding the square root
float distance2(Vec3 v1, Vec3 v2) {
    return length2(subtract(v1, v2)); 
}

// calculate the distance between two vectors
// this is the magnitude of the difference between the two vectors
float distance(Vec3 v1, Vec3 v2) {
    return length(subtract(v1, v2)); 
}
