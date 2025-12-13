#include <filesystem>
#include "BMP.hpp"
#include "RasterImage.hpp"
#include <iostream>

int main () {
    std::filesystem::path image_path = "images/sample_640_426.bmp";
    std::filesystem::path output_path = "output_images/output_sample.bmp";

    RasterImage image = BMP::load(image_path);
    BMP::save(output_path, image);
    
    return 0;
}