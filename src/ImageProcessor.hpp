// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: image processing functions: Gaussian filter and 90 degree rotation.


#ifndef IMAGE_PROCESSOR_HPP
#define IMAGE_PROCESSOR_HPP

#include "ColorRGB.hpp"
#include "Image.hpp"
#include "RasterImage.hpp"

// All result images are RasterImage instances. It decreases abstraction, but
// only to a little extent. Though, it simplifies implementation.
// Otherwise, one should realize an initializer as a paramter into every method
// which also requires modifying the Image abstraction and every derived class if done well.
class ImageProcessor
{
private:
    static ColorRGB getPixelWithBoundaryClamped(const Image&, int x, int y);
public:
    static RasterImage applyGaussianFilter(const Image& image);
    static RasterImage rotate90Clockwise(const Image& image);
    static RasterImage rotate90Antilockwise(const Image& image);
};

#endif