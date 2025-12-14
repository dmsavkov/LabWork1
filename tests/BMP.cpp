#include <gtest/gtest.h>
#include "ColorRGB.hpp"
#include "RasterImage.hpp"
#include "BMP.hpp"

static void inspectTestImage(const RasterImage& img) {
    EXPECT_EQ(img.getWidth(), 2);
    EXPECT_EQ(img.getHeight(), 2);

    ColorRGB expected_colors[2][2] = {
        { ColorRGB(255, 0, 0), ColorRGB(0, 255, 0) },
        { ColorRGB(0, 0, 255), ColorRGB(255, 255, 0) }
    };

    for (int y = 0; y < img.getHeight(); ++y) {
        for (int x = 0; x < img.getWidth(); ++x) {
            ColorRGB pixel = img.getPixel(x, y);
            EXPECT_EQ(pixel.r, expected_colors[y][x].r);
            EXPECT_EQ(pixel.g, expected_colors[y][x].g);
            EXPECT_EQ(pixel.b, expected_colors[y][x].b);
        }
    }
}

TEST(BMP, LoadAndSaveBMP) {
    std::filesystem::path input_path = "tests/data/image.bmp";
    std::filesystem::path output_path = "tests/data/image.bmp";

    RasterImage image = BMP::load(input_path);
    inspectTestImage(image);
    BMP::save(output_path, image);

    RasterImage saved_image = BMP::load(output_path);
    inspectTestImage(saved_image);
}