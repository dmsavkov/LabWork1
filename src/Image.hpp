// Pure abstraction Image.
#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <cstdint>
#include "ColorRGB.hpp"

class Image {
public:
    virtual ~Image() = default;

    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;

    virtual ColorRGB getPixel(int x, int y) const = 0;

    virtual void setPixel(int x, int y, ColorRGB color) = 0;
};

#endif