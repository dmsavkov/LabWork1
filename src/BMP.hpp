// Author: Савков Дмитрий 25.Б81-мм
// Contact: st140851@student.spbu.ru
// Description: image file handling class for BMP format.


#ifndef BMPIMAGE_HPP
#define BMPIMAGE_HPP

#include "RasterImage.hpp"
#include "Image.hpp"
#include <filesystem>
#include <string> // For static const string.
#include <cstdint>

class BMP
{
private:
    static const std::string STANDARD;
    static const int HEADER_SIZE;
    static const int INFORMATION_SIZE;

    static int getPaddingSize(int width)
    {
        return (4 - (width * 3) % 4) % 4;
    }

public:
    static RasterImage load(const std::filesystem::path& imagePath);

    // Using more general abstraction to Image.
    static void save(const std::filesystem::path& outputPath, const Image& image);
};

#pragma pack(push, 1)

struct BMPFileHeader
{
    uint16_t file_type;     // 'BM' (2 bytes)
    uint32_t file_size;     // (4 bytes)
    uint16_t reserved1;     // (2 bytes)
    uint16_t reserved2;     // (2 bytes)
    uint32_t data_offset;   // Offset to pixel data (4 bytes)
}; // Total: 14 bytes

struct BMPInfoHeader
{
    uint32_t size;          // Size of this header (40 bytes)
    int32_t width;          // (4 bytes, signed int for orientation)
    int32_t height;         // (4 bytes, signed int for orientation)
    uint16_t planes;        // Must be 1 (2 bytes)
    uint16_t bpp;           // Bits per pixel (24 for 24-bit image)
    uint32_t compression;       // 0 = BI_RGB (no compression)
    uint32_t image_size;        // may be 0 for BI_RGB, but better to fill
    int32_t  x_pixels_per_meter;
    int32_t  y_pixels_per_meter;
    uint32_t colors_used;
    uint32_t colors_important;
}; // Total: 40 bytes

#pragma pack(pop)

#endif