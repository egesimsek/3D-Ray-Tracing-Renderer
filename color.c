#include "color.h"
#include <math.h>
#include <stdlib.h>

// function to unpack a packed rgb value (from a single integer) into a Vec3
// each color component (red, green, blue) is extracted from the packed integer
// and normalized to a value between 0 and 1
Vec3 unpackRGB(unsigned int unpackedRGB) {

    // extract the red component (the highest 8 bits of packedRGB)
    // right-shift by 16 to position red bits, mask with 0xFF to isolate the 8 bits,
    // then divide by 255.0f to normalize to [0, 1]
     float redNormal = ((unpackedRGB >> 16) & 0xFF) / 255.0f;

    // extract the green component (the middle 8 bits of packedRGB)
    // right-shift by 8 to position green bits, mask with 0xFF to isolate the 8 bits,
    // then divide by 255.0f to normalize to [0, 1]
    float greenNormal = ((unpackedRGB >> 8) & 0xFF) / 255.0f;

    // extract the blue component (the lowest 8 bits of packedRGB)
    // mask with 0xFF to isolate the blue bits, then divide by 255.0f to normalize
    float blueNormal = (unpackedRGB & 0xFF) / 255.0f;

    // return the color as a Vec3 struct, which holds the normalized red, green, and blue values
    return (Vec3){redNormal, greenNormal, blueNormal};
}

// function to compare two Vec3 colors, used for sorting an array of colors
// this function compares colors component-wise (first red, then green, then blue)
// it returns a positive value if the first color is greater, negative if smaller, and zero if they are equal
int compareColor(const void *color_a, const void *color_b) {
    // temporary variables to hold unpacked values of colors a and b
    int unpacked_color_a = 0;
    int unpacked_color_b = 0;

    // loop through eevery byte of integer representation of colors a and b
    for (unsigned int color_byte = 0; color_byte < (unsigned int)sizeof(int); color_byte++) {

        // unpack every byte from colors a and b, then shifting it into correct positions
        unpacked_color_a |= ((*((unsigned char *)color_a + color_byte) & 0x0F) << (color_byte * 8));
        unpacked_color_b |= ((*((unsigned char *)color_b + color_byte) & 0x0F) << (color_byte * 8));
    }

    // return the result after comparing unpacked integer values of colors a and b
    return (unpacked_color_a < unpacked_color_b) ? -1 :
           (unpacked_color_b < unpacked_color_a) ? 1 :
           (*((int*)color_a) < *((int*)color_b)) ? -1 :
           (*((int*)color_a) > *((int*)color_b)) ? 1 : 0;
}

// function to write the color values in Vec3 format to a PPM file
// this function takes the color's normalized components (x, y, z) and converts them
// to a range of [0, 255] for the PPM file format, then writes the values to the file
void writeColour(FILE *ppmFile, Vec3 color) {
    // convert the normalized color components back to the [0, 255] range
    // multiplying by 255.0f scales the values up, and casting to unsigned char
    // ensures they fit into a byte (0-255)
    int redScaled = (int)fmin(fmax(color.x * 255.0f, 0.0f), 255.0f);

    // Scale and clamp the green component of the color to the [0, 255] range, and convert to integer
    int greenScaled = (int)fmin(fmax(color.y * 255.0f, 0.0f), 255.0f);

    // Scale and clamp the blue component of the color to the [0, 255] range, and convert to integer
    int blueScaled = (int)fmin(fmax(color.z * 255.0f, 0.0f), 255.0f);

    // write the RGB values to the file in PPM format, each on a new line
    // the PPM format requires three integers per color (r, g, b), separated by spaces
    fprintf(ppmFile, "%d %d %d ", redScaled, greenScaled, blueScaled);
}
