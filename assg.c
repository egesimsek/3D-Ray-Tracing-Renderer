#include <stdio.h>   // I/O functions
#include <stdlib.h>  // memory allocation (malloc, free)
#include <math.h>    // math functions (square root)
#include <float.h>   // for FLT_MAX (largest float value)
#include "vector.h"  // include vector header 
#include "spheres.h" // include sphere data header
#include "color.h"   // include color manipulation header

// function to trace a ray through the scene, determine the closest intersection, and calculate light intensity at that point 
float traceRay(Vec3 origin, Vec3 direction, World *world, Vec3 light_position, float light_brightness, Vec3 *color_output, Vec3 background_color_def) {
    // variable to keep track of the closest intersection distance, initialized to the maximum float value
    float closest_intersection = FLT_MAX;
     
    // pointer to the closest intersecting sphere, initialized to NULL
    Sphere *closest_sphere = NULL;

    // iterating through all spheres in the world to find the closest intersection point 
    for (int i = 0; i < world->size; i++) { 

        // variable to store the intersection distance with the current sphere 
        float intersection; 

        // checking if the ray intersects the current sphere 
        if (doesIntersect(world->spheres[i], origin, direction, &intersection)) { 

            // if the intersection is closer than any previously found and is in front of the ray origin 
            if (intersection < closest_intersection && intersection > 0) { 

                closest_intersection = intersection; 
                // update the closest intersection distance 

                closest_sphere = world->spheres[i]; 
                // update the pointer to the closest intersecting sphere 
            } 
        } 
    }

    // if no intersection is found, return the background intensity (which is 0) 
    if (!closest_sphere) { 
        *color_output = background_color_def;
        return 0.0f; // return zero intensity for the background }
    }

    // calculates position of contact on the surface of the closest intersected sphere
    Vec3 hit_position = add(origin, scalarMultiply(closest_intersection, direction));
    
    // calculates the normal vector at the intersection point on the sphere
    Vec3 normal_surface_vector = normalize(subtract(hit_position, closest_sphere->pos));
    
    // calculates the direction from the intersection point to the light source
    Vec3 light_direction_vector = normalize(subtract(light_position, hit_position));
    
    // calculates the squared distance from the intersection point to the light source
    float light_dist_sqr = length2(subtract(light_position, hit_position));

    // calculates the intensity of the light using the dot product of the normal and light direction, based on angle and distance to light source
    float light_intensity = fmax(dot(light_direction_vector, normal_surface_vector), 0.0f);

    // calculates the initial light intensity based on the inverse square law
    float light_intensity_initial = (light_brightness * light_intensity) / light_dist_sqr;
    
    // Cap the light intensity at 1.0 (max brightness)
    float light_intensity_final = fmin(1.0f, light_intensity_initial);

    // checks if the point is in a shadow by tracing a shadow ray towards light source
    for (int i = 0; i < world->size; i++) {

        // variable to store the intersection distance of the shadow ray
        float shadow_intersection;

        // offsetting the shadow ray origin slightly to avoid potential self intersection
        Vec3 shadow_origin = add(hit_position, scalarMultiply(0.002f, normal_surface_vector));

        // checks if the ray towards the light intersects another sphere
        if (doesIntersect(world->spheres[i], shadow_origin, light_direction_vector, &shadow_intersection) &&
            shadow_intersection > 0.0f && shadow_intersection * shadow_intersection < light_dist_sqr) {
            
            // sets intensity to 0 if point is in shadow 
            light_intensity_final = 0.0f;  

            break;  // exit the loop as the pixel is in shadow 
        }
    }

    // scales the spheres color using calculated light intensity and storing it
    *color_output = scalarMultiply(light_intensity_final, closest_sphere->color);
    // returns the calculated final light intensity
    return light_intensity_final;   
}

// function generates a ray direction based from a given pixel coordinate
Vec3 generateRay(float pixel_x, float pixel_y, int image_width, int image_height, float focal_length) {
    // calculates the aspect ratio from the images height and width
    float aspect_ratio = (float)image_width / image_height;

    // normalize the x cord of the pixel to // normalizing the x-coordinate of the pixel to the range [-1, 1], scaled by the aspect ratio 
    float x = (2 * (pixel_x + 0.5) / image_width - 1) * aspect_ratio; 
    
    // normalizing the y-coordinate of the pixel to the range [-1, 1] 
    float y = (1 - 2 * (pixel_y + 0.5) / image_height); 
    
    // creating and returning a normalized direction vector for the ray 
    return normalize((Vec3){x, y,-focal_length});
    
}

int main(int argc, char *argv[]) {
    // checks to see if 3 arguments are given
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // opens inputed file
    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) { 
        // if file is unable to be opened, print error code
        fprintf(stderr, "Error: Could not open input file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // read scene parameters from input files
    int image_width, image_height;  // store image width and height
    float viewport_height, focal_length;  // store viewpoints height and cameras focal length
    Vec3 light_position;  // create a vector to store the lights position
    float light_brightness;  // store brightness of light
    int num_colors;  // store number of colors within scene

    // read image dimensions from input file
    fscanf(input_file, "%d %d", &image_width, &image_height);
    
    // read viewport height and focal length from input file
    fscanf(input_file, "%f %f", &viewport_height, &focal_length);

    // read psoition of light source as a 3d vector, along with brightness
    fscanf(input_file, "%f %f %f %f", &light_position.x, &light_position.y, &light_position.z, &light_brightness);

    // read number of color within scene
    fscanf(input_file, "%d", &num_colors);

    // dynamically allocate memory to store colors within scene
    unsigned int *colors = malloc(num_colors * sizeof(unsigned int));
    if (!colors) {  
        // if allocation fails display an error and exit
        fprintf(stderr, "Error: Unable to allocate memory for colors.\n");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < num_colors; i++) {
        fscanf(input_file, "%x", &colors[i]);  // reads each color in hexadecimal form 
    }

    // sort the color using qsort function along with the comparison function
    qsort(colors, num_colors, sizeof(unsigned int), compareColor);

    int background_color_index;  //  store index of backgroun color
    fscanf(input_file, "%d", &background_color_index);

    // extract the background color using the sorted palette
    Vec3 background_color = unpackRGB(colors[background_color_index]);

    // read the number of spheres in the scene
    int num_spheres;
    fscanf(input_file, "%d", &num_spheres);

    // initialize world (container for spheres)
    World world;
    worldInit(&world);

    // iterate over each sphere described within input file  
    for (int i = 0; i < num_spheres; i++) {
        Vec3 sphere_position; // stores sphere position
        float sphere_radius;  // stores spherer radius
        int sphere_color_index;  // stores color index of sphere

        // read sphere position as 3d vector, radius, and color
        fscanf(input_file, "%f %f %f %f %d", &sphere_position.x, &sphere_position.y, &sphere_position.z, &sphere_radius, &sphere_color_index);

        // set sphere color to color from array, by unpacking the color from HEX to RGB (will be implemented later on)
        Vec3 sphere_color = unpackRGB(colors[sphere_color_index]);

        // creates new sphere object with given paramaters
        Sphere *sphere = createSphere(sphere_radius, sphere_position, sphere_color);

        // add newly created sphere to world 
        addSphere(&world, sphere);
    }

    free(colors);  // frees dynamically allocated memory for colors
    fclose(input_file);  // closes input file since no longer needed

    Vec3 *pixel_data = malloc(image_width * image_height * sizeof(Vec3));
    // error handling if memory allocation of pixels ends up 
    if (!pixel_data) { 
        fprintf(stderr, "Error: Unable to allocate memory for pixel data.\n");
        freeWorld(&world);
        return EXIT_FAILURE;
    }

    // initial camera position at origin of (0, 0, 0)
    Vec3 camera_coordinates = {0, 0, 0};

    // loop over each pixel in the image by iterating through its vertical (y-coordinate) and horizontal (x-coordinate) dimensions
    for (int pixel_y_coordinate = 0; pixel_y_coordinate < image_height; pixel_y_coordinate++) {
        // outer loop processes each row of pixels, starting from the top (y = 0) to the bottom (y = image_height - 1)

        // inner loop processes each column of pixels in the current row, starting from the leftmost pixel (x = 0)
        // to the rightmost pixel (x = image_width - 1)
        for (int pixel_x_coordinate = 0; pixel_x_coordinate < image_width; pixel_x_coordinate++) {
            
            // intialize collected color to black for anti aliasing
            Vec3 collected_color = {0, 0, 0};   

            // perform multi sample anti aliasing
            for (int offset_y = 0; offset_y < 3; offset_y++) {
                for (int offset_x = 0; offset_x < 3; offset_x++) {

                    // calculate sub pixel coordinates for both x and y coordinate
                    float subpixel_x_coordinate = pixel_x_coordinate + (offset_x - 1) / 3.0f;
                    float subpixel_y_coordinate = pixel_y_coordinate + (offset_y - 1) / 3.0f;

                    // generate subpixel ray direction
                    Vec3 ray_direction_vector = generateRay(subpixel_x_coordinate, subpixel_y_coordinate, image_width, image_height, focal_length);
                    
                    // initialize color to black
                    Vec3 initial_color = {0, 0, 0}; 

                    // traces ray and calculates resulting color
                    traceRay(camera_coordinates, ray_direction_vector, &world, light_position, light_brightness, &initial_color, background_color);

                    // collect the final calculated color
                    collected_color = add(collected_color, initial_color);
                }
            }
            // store the average of 9 sample colors into the pixel data 
            pixel_data[pixel_y_coordinate * image_width + pixel_x_coordinate] = scalarDivide(collected_color, 9.0f);
        }
    }

    // // open output file for wrting basef on path provided by second argument
    FILE *output_file = fopen(argv[2], "w");
    // checks if file was succesfully opened
    if (!output_file) {  
        fprintf(stderr, "Error: Unable to open output file %s\n", argv[2]);
        free(pixel_data);
        
        // free all memory associated with the set world
        freeWorld(&world);
        return EXIT_FAILURE;  // exits program if input file cannot be opened
    }

    // writes the PPM header in P3 format onto the outputed file
    fprintf(output_file, "P3\n%d %d\n255\n", image_width, image_height);

    // loop through each pixel and write its color onto the output file
    for (int pixel_y_coordinate = 0; pixel_y_coordinate < image_height; pixel_y_coordinate++) {
        for (int pixel_x_coordinate = 0; pixel_x_coordinate < image_width; pixel_x_coordinate++) {
            writeColour(output_file, pixel_data[pixel_y_coordinate * image_width + pixel_x_coordinate]);
        }
        // newline after row
        fprintf(output_file, "\n");
    }

    // close the output file, along with freeing the entire allocated memory
    fclose(output_file);

    // free memory in the pixel data
    free(pixel_data);

    // free the world memory with its spheres
    freeWorld(&world);

    // return exit success 
    return EXIT_SUCCESS;
}
