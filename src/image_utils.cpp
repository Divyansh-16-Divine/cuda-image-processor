
#define _USE_MATH_DEFINES
#include "image_processor.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cmath>
#include <algorithm>

// Simple PPM image format reader/writer
ImageData *readPPMImage(const std::string &filename)
{
    ImageData *imgData = new ImageData();
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open())
    {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        delete imgData;
        return nullptr;
    }

    std::string magic;
    int width, height, maxval;

    file >> magic >> width >> height >> maxval;
    file.ignore(1); // Skip whitespace

    if (magic != "P6" && magic != "P5")
    {
        std::cerr << "Error: Unsupported PPM format" << std::endl;
        file.close();
        delete imgData;
        return nullptr;
    }

    imgData->width = width;
    imgData->height = height;
    imgData->channels = (magic == "P6") ? 3 : 1;
    imgData->is_allocated = false;

    int image_size = width * height * imgData->channels;
    imgData->host_data = new uint8_t[image_size];
    imgData->device_data = nullptr;

    file.read(reinterpret_cast<char *>(imgData->host_data), image_size);
    file.close();

    std::cout << "Loaded image: " << filename << " (" << width << "x" << height << ", " << imgData->channels << " channels)" << std::endl;

    return imgData;
}

bool writePPMImage(const std::string &filename, const ImageData *imgData)
{
    std::ofstream file(filename, std::ios::binary);

    if (!file.is_open())
    {
        std::cerr << "Error: Cannot create output file " << filename << std::endl;
        return false;
    }

    std::string magic = (imgData->channels == 3) ? "P6" : "P5";
    file << magic << "\n";
    file << imgData->width << " " << imgData->height << "\n";
    file << "255\n";

    int image_size = imgData->width * imgData->height * imgData->channels;
    file.write(reinterpret_cast<const char *>(imgData->host_data), image_size);
    file.close();

    std::cout << "Saved image: " << filename << std::endl;
    return true;
}

// Simple test image generator
ImageData *generateTestImage(int width, int height, int channels)
{
    ImageData *imgData = new ImageData();
    imgData->width = width;
    imgData->height = height;
    imgData->channels = channels;
    imgData->is_allocated = false;
    imgData->device_data = nullptr;

    int image_size = width * height * channels;
    imgData->host_data = new uint8_t[image_size];

    // Create a gradient pattern
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            for (int c = 0; c < channels; c++)
            {
                int idx = (y * width + x) * channels + c;
                imgData->host_data[idx] = (uint8_t)((x * 255) / width);
            }
        }
    }

    return imgData;
}

// Print image statistics
void printImageStatistics(const ImageData *imgData)
{
    if (!imgData || !imgData->host_data)
    {
        std::cout << "Invalid image data" << std::endl;
        return;
    }

    int image_size = imgData->width * imgData->height * imgData->channels;
    uint8_t min_val = 255, max_val = 0;
    double sum = 0.0;

    for (int i = 0; i < image_size; i++)
    {
        min_val = std::min(min_val, imgData->host_data[i]);
        max_val = std::max(max_val, imgData->host_data[i]);
        sum += imgData->host_data[i];
    }

    double mean = sum / image_size;

    std::cout << "\n=== Image Statistics ===" << std::endl;
    std::cout << "Dimensions: " << imgData->width << "x" << imgData->height << std::endl;
    std::cout << "Channels: " << imgData->channels << std::endl;
    std::cout << "Min value: " << (int)min_val << std::endl;
    std::cout << "Max value: " << (int)max_val << std::endl;
    std::cout << "Mean value: " << mean << std::endl;
    std::cout << "========================\n"
              << std::endl;
}

// Create a Gaussian kernel
float *createGaussianKernel(float sigma, int &kernel_size)
{
    kernel_size = (int)(6 * sigma + 1);
    if (kernel_size % 2 == 0)
        kernel_size++;

    float *kernel = new float[kernel_size * kernel_size];
    float s = 2.0f * sigma * sigma;
    float sum = 0.0f;
    int offset = kernel_size / 2;

    for (int y = -offset; y <= offset; y++)
    {
        for (int x = -offset; x <= offset; x++)
        {
            float value = (1.0f / ((float)M_PI * s)) * exp(-(x * x + y * y) / s);
            kernel[(y + offset) * kernel_size + (x + offset)] = value;
            sum += value;
        }
    }

    // Normalize
    for (int i = 0; i < kernel_size * kernel_size; i++)
    {
        kernel[i] /= sum;
    }

    return kernel;
}
