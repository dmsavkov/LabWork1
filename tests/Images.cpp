// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: GoogleTest unit tests for basic data types (ColorRGB) and RasterImage pixel access.

#include <gtest/gtest.h>
#include "ColorRGB.hpp"
#include "RasterImage.hpp"

TEST(ColorRGB, ColorRGBInitialization)
{
    ColorRGB color1;
    EXPECT_EQ(color1.r, 0);
    EXPECT_EQ(color1.g, 0);
    EXPECT_EQ(color1.b, 0);

    ColorRGB color2(255, 128, 64);
    EXPECT_EQ(color2.r, 255);
    EXPECT_EQ(color2.g, 128);
    EXPECT_EQ(color2.b, 64);
}

TEST(RasterImage, RasterImageBasicOperations)
{
    RasterImage img(2, 2);
    EXPECT_EQ(img.getWidth(), 2);
    EXPECT_EQ(img.getHeight(), 2);

    ColorRGB red(255, 0, 0);
    ColorRGB green(0, 255, 0);
    img.setPixel(0, 0, red);
    img.setPixel(1, 1, red);
    img.setPixel(1, 0, green);
    img.setPixel(0, 1, green);

    EXPECT_EQ(img.getPixel(0, 0).r, 255);
    EXPECT_EQ(img.getPixel(0, 0).g, 0);
    EXPECT_EQ(img.getPixel(0, 0).b, 0);

    EXPECT_EQ(img.getPixel(1, 0).r, 0);
    EXPECT_EQ(img.getPixel(1, 0).g, 255);
    EXPECT_EQ(img.getPixel(1, 0).b, 0);

    EXPECT_EQ(img.getPixel(1, 1).r, 255);
    EXPECT_EQ(img.getPixel(1, 1).g, 0);
    EXPECT_EQ(img.getPixel(1, 1).b, 0);

    EXPECT_EQ(img.getPixel(0, 1).r, 0);
    EXPECT_EQ(img.getPixel(0, 1).g, 255);
    EXPECT_EQ(img.getPixel(0, 1).b, 0);
}

