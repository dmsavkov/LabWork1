// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: GoogleTest unit tests for ImageProcessor transformations and filtering.

#include <gtest/gtest.h>
#include "ColorRGB.hpp"
#include "BMP.hpp"
#include <filesystem>
#include "ImageProcessor.hpp"

static void expectColorEq(const ColorRGB& actual, const ColorRGB& expected)
{
    EXPECT_EQ(actual.r, expected.r);
    EXPECT_EQ(actual.g, expected.g);
    EXPECT_EQ(actual.b, expected.b);
}

class TransformTest : public ::testing::Test
{
protected:
    RasterImage image = RasterImage(3, 2);
    const ColorRGB expected[2][3] =
    {
        { ColorRGB(0, 255, 255), ColorRGB(0, 0, 255), ColorRGB(255, 0, 0) },
        { ColorRGB(255, 0, 255), ColorRGB(255, 255, 0), ColorRGB(0, 255, 0) }
    };

    void SetUp() override
    {
        for (int y = 0; y < image.getHeight(); ++y)
        {
            for (int x = 0; x < image.getWidth(); ++x)
            {
                image.setPixel(x, y, expected[y][x]);
            }
        }
    }

    void TearDown() override
    {
        // Cleanup if necessary
    }
};

TEST_F(TransformTest, Rotate90Clockwise)
{
    RasterImage rotated_image = ImageProcessor::rotate90Clockwise(image);

    EXPECT_EQ(rotated_image.getWidth(), image.getHeight());
    EXPECT_EQ(rotated_image.getHeight(), image.getWidth());

    for (int y = 0; y < rotated_image.getHeight(); ++y)
    {
        for (int x = 0; x < rotated_image.getWidth(); ++x)
        {
            const int srcX = y;
            const int srcY = image.getHeight() - 1 - x;
            expectColorEq(rotated_image.getPixel(x, y), expected[srcY][srcX]);
        }
    }
}

TEST_F(TransformTest, Rotate90Anticlockwise)
{
    RasterImage rotated_image = ImageProcessor::rotate90Antilockwise(image);

    EXPECT_EQ(rotated_image.getWidth(), image.getHeight());
    EXPECT_EQ(rotated_image.getHeight(), image.getWidth());

    for (int y = 0; y < rotated_image.getHeight(); ++y)
    {
        for (int x = 0; x < rotated_image.getWidth(); ++x)
        {
            const int srcX = image.getWidth() - 1 - y;
            const int srcY = x;
            expectColorEq(rotated_image.getPixel(x, y), expected[srcY][srcX]);
        }
    };
}

TEST_F(TransformTest, ApplyGaussianFilterDefault)
{
    RasterImage filtered_image = ImageProcessor::applyGaussianFilter(image);

    EXPECT_EQ(filtered_image.getWidth(), image.getWidth());
    EXPECT_EQ(filtered_image.getHeight(), image.getHeight());

    const ColorRGB expectedGaussianFirstRow[1][3] =
    {
        ColorRGB(63, 159, 239), ColorRGB(95,95,159), ColorRGB(159,63,47)
    };

    for (int x = 0; x < filtered_image.getWidth(); ++x)
    {
        expectColorEq(filtered_image.getPixel(x, 0), expectedGaussianFirstRow[0][x]);
    };
}

