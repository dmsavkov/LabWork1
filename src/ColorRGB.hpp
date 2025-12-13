// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: RGB Color structure used to represent image pixels.


#ifndef COLOR_HPP
#define COLOR_HPP

#include <cstdint>

struct ColorRGB {
    uint8_t r;
    uint8_t g;
    uint8_t b;

    // Required for dynamic initialization.
    ColorRGB() : r(0), g(0), b(0) {}

    ColorRGB(uint8_t red, uint8_t green, uint8_t blue) 
        : r(red), g(green), b(blue) {}
};

#endif