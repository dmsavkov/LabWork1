#include "BMP.hpp"
#include <fstream>

const std::string BMP::STANDARD = "BM";
const int BMP::HEADER_SIZE = 14;
const int BMP::INFORMATION_SIZE = 40;

RasterImage BMP::load(const std::filesystem::path& imagePath)
{
    std::ifstream file(imagePath, std::ios::in | std::ios::binary);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file: " + imagePath.string());
    }

    BMPFileHeader fileHeader;
    BMPInfoHeader infoHeader;

    file.read(reinterpret_cast<char*>(&fileHeader), HEADER_SIZE);
    file.read(reinterpret_cast<char*>(&infoHeader), INFORMATION_SIZE);

    // Skipping empty up to start of raw data.
    file.seekg(fileHeader.data_offset, std::ios::beg);

    RasterImage image(infoHeader.width, infoHeader.height);
    int rowPadding = BMP::getPaddingSize(infoHeader.width);

    for (int y = 0; y < infoHeader.height; ++y)
    {
        for (int x = 0; x < infoHeader.width; ++x)
        {
            uint8_t b, g, r;
            file.read(reinterpret_cast<char*>(&b), 1);
            file.read(reinterpret_cast<char*>(&g), 1);
            file.read(reinterpret_cast<char*>(&r), 1);
            image.setPixel(x, infoHeader.height - 1 - y, ColorRGB(r, g, b));
        }
        file.ignore(rowPadding);
    }

    return image;
}

void BMP::save(const std::filesystem::path& outputPath, const Image& image)
{
    std::filesystem::path parent_path = outputPath.parent_path();
    if (!parent_path.empty() && !std::filesystem::exists(parent_path))
    {
        std::filesystem::create_directories(parent_path);
    }

    std::ofstream file(outputPath, std::ios::out | std::ios::binary);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file for writing: " + outputPath.string());
    }

    int width = image.getWidth();
    int height = image.getHeight();
    int rowPadding = BMP::getPaddingSize(width);
    int rowSize = width * 3 + rowPadding;
    int dataSize = rowSize * height;

    BMPFileHeader fileHeader;
    fileHeader.file_type = 0x4D42; // instead of 'BM' because dtype is uint
    fileHeader.file_size = HEADER_SIZE + INFORMATION_SIZE + dataSize;
    fileHeader.reserved1 = 0;
    fileHeader.reserved2 = 0;
    fileHeader.data_offset = HEADER_SIZE + INFORMATION_SIZE;

    BMPInfoHeader infoHeader;
    infoHeader.size = INFORMATION_SIZE;
    infoHeader.width = width;
    infoHeader.height = height;
    infoHeader.planes = 1;
    infoHeader.bpp = 24;
    infoHeader.compression = 0;
    infoHeader.image_size = dataSize;
    infoHeader.x_pixels_per_meter = 0;
    infoHeader.y_pixels_per_meter = 0;
    infoHeader.colors_used = 0;
    infoHeader.colors_important = 0;

    file.write(reinterpret_cast<const char*>(&fileHeader), HEADER_SIZE);
    file.write(reinterpret_cast<const char*>(&infoHeader), INFORMATION_SIZE);

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            ColorRGB color = image.getPixel(x, height - 1 - y);
            uint8_t b = color.b;
            uint8_t g = color.g;
            uint8_t r = color.r;
            file.write(reinterpret_cast<const char*>(&b), 1);
            file.write(reinterpret_cast<const char*>(&g), 1);
            file.write(reinterpret_cast<const char*>(&r), 1);
        }
        for (int p = 0; p < rowPadding; ++p)
        {
            uint8_t paddingByte = 0;
            file.write(reinterpret_cast<const char*>(&paddingByte), 1);
        }
    }
}

