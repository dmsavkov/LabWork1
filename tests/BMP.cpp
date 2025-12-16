// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: GoogleTest unit tests for BMP load/save (24-bit uncompressed) using a small
//              generated image and round-trip verification.

#include <gtest/gtest.h>
#include "ColorRGB.hpp"
#include "RasterImage.hpp"
#include "BMP.hpp"

static void inspectTestImage(const RasterImage& img)
{
    EXPECT_EQ(img.getWidth(), 2);
    EXPECT_EQ(img.getHeight(), 2);

    ColorRGB expected_colors[2][2] =
    {
        { ColorRGB(255, 0, 0), ColorRGB(0, 255, 0) },
        { ColorRGB(0, 0, 255), ColorRGB(255, 255, 0) }
    };

    for (int y = 0; y < img.getHeight(); ++y)
    {
        for (int x = 0; x < img.getWidth(); ++x)
        {
            ColorRGB pixel = img.getPixel(x, y);
            EXPECT_EQ(pixel.r, expected_colors[y][x].r);
            EXPECT_EQ(pixel.g, expected_colors[y][x].g);
            EXPECT_EQ(pixel.b, expected_colors[y][x].b);
        }
    }
}

TEST(BMP, LoadAndSaveBMP)
{
    std::filesystem::path input_path = "tests/image.bmp";
    std::filesystem::path output_path = "tests/image.bmp";

    RasterImage image = RasterImage(2, 2);
    image.setPixel(0, 0, ColorRGB(255, 0, 0));     // Red
    image.setPixel(1, 0, ColorRGB(0, 255, 0));     // Green
    image.setPixel(0, 1, ColorRGB(0, 0, 255));     // Blue
    image.setPixel(1, 1, ColorRGB(255, 255, 0));   // Yellow
    BMP::save(input_path, image);

    RasterImage saved_image = BMP::load(output_path);
    inspectTestImage(saved_image);

    // Clean up test file
    std::filesystem::remove(input_path);
}