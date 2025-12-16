// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: RasterImage class implementated as an abstraction of Image for raster images.


#ifndef RASTER_IMAGE_HPP
#define RASTER_IMAGE_HPP

#include "Image.hpp"
#include "ColorRGB.hpp"
#include <vector>

class RasterImage : public Image
{
private:
    int w;
    int h;
    std::vector<ColorRGB> data;

public:
    RasterImage(int width, int height)
        : w(width), h(height), data(width * height) {}

    int getWidth() const override
    {
        return w;
    }
    int getHeight() const override
    {
        return h;
    }

    ColorRGB getPixel(int x, int y) const override
    {
        return data[y * w + x];
    }

    void setPixel(int x, int y, ColorRGB color) override
    {
        data[y * w + x] = color;
    }
};

#endif