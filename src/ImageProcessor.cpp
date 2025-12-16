#include "ImageProcessor.hpp"
#include "Image.hpp"
#include "RasterImage.hpp"

// For top left and bottom right cells (e.g. (-1, -1), (w, h)) we clamp to the nearest
// valid pixel (0, 0) because there is no valid pixel outside the image boundaries.
// On the other hand, skipping it leads to an assumption that the corners are black
// because the value is considered 0.
ColorRGB ImageProcessor::getPixelWithBoundaryClamped(const Image& image, int x, int y)
{
    int clamped_x = std::max(0, std::min(x, image.getWidth() - 1));
    int clamped_y = std::max(0, std::min(y, image.getHeight() - 1));
    return image.getPixel(clamped_x, clamped_y);
}

RasterImage ImageProcessor::applyGaussianFilter(const Image& image)
{
    const float kernel[3][3] =
    {
        {1 / 16.0f, 2 / 16.0f, 1 / 16.0f},
        {2 / 16.0f, 4 / 16.0f, 2 / 16.0f},
        {1 / 16.0f, 2 / 16.0f, 1 / 16.0f}
    };

    int w = image.getWidth();
    int h = image.getHeight();
    RasterImage result(w, h);

    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            float r_sum = 0.0f;
            float g_sum = 0.0f;
            float b_sum = 0.0f;

            for (int ky = -1; ky <= 1; ++ky)
            {
                for (int kx = -1; kx <= 1; ++kx)
                {
                    ColorRGB pixel = getPixelWithBoundaryClamped(image, x + kx, y + ky);
                    float weight = kernel[ky + 1][kx + 1];

                    r_sum += pixel.r * weight;
                    g_sum += pixel.g * weight;
                    b_sum += pixel.b * weight;
                }
            }

            result.setPixel(x, y, ColorRGB(
                                static_cast<uint8_t>(std::min(std::max(int(r_sum), 0), 255)),
                                static_cast<uint8_t>(std::min(std::max(int(g_sum), 0), 255)),
                                static_cast<uint8_t>(std::min(std::max(int(b_sum), 0), 255))
                            ));
        }
    }

    return result;
}

RasterImage ImageProcessor::rotate90Clockwise(const Image& image)
{
    int w = image.getWidth();
    int h = image.getHeight();
    RasterImage result(h, w);

    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            result.setPixel(h - 1 - y, x, image.getPixel(x, y));
        }
    }

    return result;
}

RasterImage ImageProcessor::rotate90Antilockwise(const Image& image)
{
    int w = image.getWidth();
    int h = image.getHeight();
    RasterImage result(h, w);

    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            result.setPixel(y, w - 1 - x, image.getPixel(x, y));
        }
    }

    return result;
}

