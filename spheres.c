#include "spheres.h"
#include "vector.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

// initialize world with empty dynamic array of spheres
void worldInit(World *world) {
    
    // allocate memory for array of sphere pointers with intial capacity
    world->spheres = malloc(4 * sizeof(Sphere*));

    // check if memory allocation was succesful
    if (world->spheres == NULL) {

        // print statement for memory allocation error
        fprintf(stderr, "Error: Memory allocation failed for spheres array.\n");

        // exit program with an error code if memory allocation happens to fail
        exit(EXIT_FAILURE); 
    }
    // no spheres initially within world
    world->size = 0;           

    // set initial capacity for four spheres  
    world->capacity = 4;            
}

// free all memory associted with world, including individual sphere and array itself
void freeWorld(World *world) {
    // loop through array to free each individual sphere memory
    for (int i = 0; i < world->size; i++) {
        // free memory allocated for each sphere
        free(world->spheres[i]);  
    }
    // free memory allocated for array of sphere pointers
    free(world->spheres);         
    // set array pointer to null to avoid dangling pointers
    world->spheres = NULL;        
    // reset size to indicate no spheres present in world
    world->size = 0;              
    // reset capacity back to zero
    world->capacity = 0;          
}

// create a new sphere object with specificed radius, position, and color, and return pointer to it
Sphere *createSphere(float sphere_radius, Vec3 sphere_position, Vec3 sphere_color) {
    // allocated memory for single new sphere object
    Sphere *newSphere = malloc(sizeof(Sphere)); 

    // ckecks if memory allocation for sphere was succesful
    if (!newSphere) { 
        // exit promgram with am error code if memory allocation fails
        fprintf(stderr, "Error: Memory allocation failed for createSphere.\n");

        exit(EXIT_FAILURE);
    }
    // set position of sphere
    newSphere->pos = sphere_position; 
    // set radius of sphere
    newSphere->r = sphere_radius;    
    // set color of  sphere
    newSphere->color = sphere_color; 
    // return pointer to newly created sphere object
    return newSphere;                
}

void addSphere(World *world, Sphere *newSphere) {
    // check if array is full by comparing size and capacity
    if (world->size >= world->capacity) { 

        // double the capacity to make more space for more spheres
        int updated_world_capacity = world->capacity * 2; 

        // reallocate memory for the array with updated capacity
        Sphere **expanded_array = realloc(world->spheres, updated_world_capacity * sizeof(Sphere*)); 

        // check if reallocation is succesful
        if (!expanded_array) {
            fprintf(stderr, "Error: Memory reallocation failed in addSphere.\n");
            exit(EXIT_FAILURE); // exit program with error code if memory allocation fails
        }
        // update spheres pointer to newly allocated memory
        world->spheres = expanded_array; 
        
        // update to new capacity of the world
        world->capacity = updated_world_capacity; 
    }
    // add new sphere to array at current size index
    // and increment size for added sphere
    world->spheres[world->size++] = newSphere;
}

// determines if a ray intersects a sphere and calculates the intersection distance
int doesIntersect(const Sphere *sphere, Vec3 rayPos, Vec3 rayDir, float *t) {
    // obtain position of the spheres centre and radius 
    Vec3 sphere_centre = sphere->pos;
    float sphere_radius = sphere->r; 

    // calculate vector from sphere centre to the ray origin
    Vec3 ray_to_sphere_vector = subtract(rayPos, sphere_centre);

    // calculate the quadratic equation coefficients
    // a is the dot product of the ray direction with itself
    float coeff_a = dot(rayDir, rayDir); 

    // b is two times the dot product of the ray direction and vector v
    float coeff_b = 2 * dot(rayDir, ray_to_sphere_vector); 

    // c is the squared length of vector v minus the squared radius of the sphere
    float coeff_c = dot(ray_to_sphere_vector, ray_to_sphere_vector) - (sphere_radius * sphere_radius);

    // calculate discriminant of quadratic equation
    float discriminant = (coeff_b * coeff_b) - (4 * coeff_a * coeff_c);

    // checks if  discriminant is negative
    if (discriminant < 0) { 
        // no intersection is present if discriminant is negative
        return 0; 
    }

    // calculate the square root of the discriminant for solving the quadratic equation
    float sqrt_discriminant = sqrt(discriminant);

    // calmpute the two potential solutions/roots of the quadratic equation
    float first_root = (-coeff_b - sqrt_discriminant) / (2 * coeff_a);
    float second_root = (-coeff_b + sqrt_discriminant) / (2 * coeff_a);

    // Find the nearest positive root (smallest positive t value)

    // if both roots are positive
    if (first_root > 0 && second_root > 0) {
         // set intersection time to the smaller one of the two roots
        *t = fmin(first_root, second_root);  
        // return 1 to indicate intersection
        return 1;           
        
    // if only first root is positive   
    } else if (first_root > 0) {  
        // set intersection time to first root
        *t = first_root; 
        // return 1 to indicate an intersection
        return 1;           

    // if only secondroot is positive
    } else if (second_root > 0) {    
        // set intersection time to second root
        *t = second_root; 
        // return 1 to indicate an intersection
        return 1;           
    }
    // no intersection if both roots are nonpositive
    return 0; 
}