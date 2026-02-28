#ifndef IMAGE_PROCESSOR_H
#define IMAGE_PROCESSOR_H

#include <string>
#include <vector>
#include <cstdint>

// Structure to hold image data
struct ImageData
{
    uint8_t *host_data;
    uint8_t *device_data;
    int width;
    int height;
    int channels;
    bool is_allocated;
};

// Forward declarations for CUDA kernel launch functions
extern "C" void launchHistogramEqualization(uint8_t *d_input, uint8_t *d_output, int *d_histogram, int width, int height, int channels);
extern "C" void launchGaussianBlur(uint8_t *d_input, uint8_t *d_output, int width, int height, int channels, float *d_kernel, int kernel_size);
extern "C" void launchBrightnessAdjustment(uint8_t *d_input, uint8_t *d_output, int size, float brightnessFactor);
extern "C" void launchContrastAdjustment(uint8_t *d_input, uint8_t *d_output, int size, float contrastFactor);

// Image processing operations
class ImageProcessor
{
public:
    ImageProcessor();
    ~ImageProcessor();

    // Load image from PPM file (simple format)
    ImageData *loadImage(const std::string &filename);

    // Save image to PPM file
    bool saveImage(const ImageData *imgData, const std::string &filename);

    // GPU Histogram Equalization
    bool histogramEqualization(ImageData *imgData);

    // GPU Gaussian Blur filter
    bool gaussianBlur(ImageData *imgData, float sigma = 1.0f);

    // GPU Brightness adjustment
    bool adjustBrightness(ImageData *imgData, float brightnessFactor);

    // GPU Contrast adjustment
    bool adjustContrast(ImageData *imgData, float contrastFactor);

    // Allocate GPU memory
    bool allocateGPUMemory(ImageData *imgData);

    // Copy image to GPU
    bool copyImageToGPU(ImageData *imgData);

    // Copy image from GPU
    bool copyImageFromGPU(ImageData *imgData);

    // Free GPU memory
    bool freeGPUMemory(ImageData *imgData);

    // Free CPU memory
    bool freeImageData(ImageData *imgData);

    // Print image statistics
    void printImageStats(const ImageData *imgData);

private:
    bool initialized;
};

#endif // IMAGE_PROCESSOR_H
