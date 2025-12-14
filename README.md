# LabWork1 — BMP Image Loader & Processor (C++)

## Author

Савков Дмитрий 25.Б81-мм

## Contacts

st140851@student.spbu.ru

## Description

C++ project for loading, transforming, filtering, and saving uncompressed **24-bit BMP** images using only the C++ Standard Library.

Key components:

- BMP parsing/saving: [`BMP`](src/BMP.hpp) ([`BMP::load`](src/BMP.cpp), [`BMP::save`](src/BMP.cpp))
- In-memory image model: [`RasterImage`](src/RasterImage.hpp) implementing [`Image`](src/Image.hpp)
- Image transformations/filters: [`ImageProcessor`](src/ImageProcessor.hpp)
  - [`ImageProcessor::rotate90Clockwise`](src/ImageProcessor.cpp)
  - [`ImageProcessor::rotate90Antilockwise`](src/ImageProcessor.cpp)
  - [`ImageProcessor::applyGaussianFilter`](src/ImageProcessor.cpp)

The entry point is [`src/main.cpp`](src/main.cpp), which reads a BMP path, generates rotated versions, applies a Gaussian blur, and writes outputs to `output_images/`.

## Requirements

- g++ with C++17 support
- GNU Make
- GoogleTest for unit tests (linked via `-lgtest -lgtest_main -pthread` in [`Makefile`](Makefile))

## Build

```sh
make
```

## Run

```sh
./bmpImageProcessor
```

## Test

```sh
./run_tests
```
