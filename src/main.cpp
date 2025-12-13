#include <filesystem>
#include "BMP.hpp"
#include "RasterImage.hpp"
#include <iostream>

static std::string readLine(const char* prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

int main () {
    std::filesystem::path image_path = readLine("Enter BMP image path (Linux style): ");
    std::filesystem::path output_path = readLine("Enter output BMP image path (default: output_images/input_name): ");
    
    if (output_path.empty()) {
        output_path = std::filesystem::path("output_images") / image_path.filename();
    }

    RasterImage image = BMP::load(image_path);
    BMP::save(output_path, image);
    
    return 0;
}