// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: Program entry point. Loads a 24-bit BMP image, writes the original,
//              rotated variants, and a Gaussian-filtered version to output_images/.

#include <filesystem>
#include "BMP.hpp"
#include "RasterImage.hpp"
#include <iostream>
#include "ImageProcessor.hpp"

static std::string readLine(const char* prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

int main () {
    std::filesystem::path image_path = readLine("Enter BMP image path (Linux style): ");
    std::filesystem::path output_path = "output_images";

    RasterImage image = BMP::load(image_path);
    BMP::save(output_path / "default.bmp", image);

    RasterImage gaussian_filtered = ImageProcessor::applyGaussianFilter(image);
    BMP::save(output_path / "gaussian_filtered.bmp", gaussian_filtered);

    RasterImage rotated_clockwise = ImageProcessor::rotate90Clockwise(image);
    BMP::save(output_path / "rotated_clockwise.bmp", rotated_clockwise);

    RasterImage rotated_anticlockwise = ImageProcessor::rotate90Antilockwise(image);
    BMP::save(output_path / "rotated_anticlockwise.bmp", rotated_anticlockwise);
    
    return 0;
}