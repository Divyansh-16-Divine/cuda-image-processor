#include "image_processor.h"
#include <cuda_runtime.h>
#include <iostream>
#include <cstring>

// Forward declarations from cuda_kernels.cu
extern void launchHistogramEqualization(uint8_t *d_input, uint8_t *d_output, int *d_histogram, int width, int height, int channels);
extern void launchGaussianBlur(uint8_t *d_input, uint8_t *d_output, int width, int height, int channels, float *d_kernel, int kernel_size);
extern void launchBrightnessAdjustment(uint8_t *d_input, uint8_t *d_output, int size, float brightnessFactor);
extern void launchContrastAdjustment(uint8_t *d_input, uint8_t *d_output, int size, float contrastFactor);

// Forward declarations from image_utils.cpp
extern ImageData *readPPMImage(const std::string &filename);
extern bool writePPMImage(const std::string &filename, const ImageData *imgData);
extern ImageData *generateTestImage(int width, int height, int channels);
extern void printImageStatistics(const ImageData *imgData);
extern float *createGaussianKernel(float sigma, int &kernel_size);

ImageProcessor::ImageProcessor() : initialized(true)
{
    // Check if CUDA is available
    int device_count = 0;
    cudaError_t err = cudaGetDeviceCount(&device_count);

    if (err != cudaSuccess || device_count == 0)
    {
        std::cerr << "No CUDA devices found!" << std::endl;
        std::cerr << "CUDA Error: " << cudaGetErrorString(err) << std::endl;
        initialized = false;
        return;
    }

    // Set device 0 as the active device
    err = cudaSetDevice(0);
    if (err != cudaSuccess)
    {
        std::cerr << "Failed to set CUDA device: " << cudaGetErrorString(err) << std::endl;
        initialized = false;
        return;
    }

    // Verify device is properly initialized
    cudaDeviceProp prop;
    err = cudaGetDeviceProperties(&prop, 0);
    if (err != cudaSuccess)
    {
        std::cerr << "Failed to get device properties: " << cudaGetErrorString(err) << std::endl;
        initialized = false;
        return;
    }

    std::cout << "ImageProcessor initialized on CUDA device: " << prop.name << std::endl;
    std::cout << "Compute Capability: " << prop.major << "." << prop.minor << std::endl;
}

ImageProcessor::~ImageProcessor()
{
    cudaDeviceReset();
}

ImageData *ImageProcessor::loadImage(const std::string &filename)
{
    return readPPMImage(filename);
}

bool ImageProcessor::saveImage(const ImageData *imgData, const std::string &filename)
{
    return writePPMImage(filename, imgData);
}

bool ImageProcessor::allocateGPUMemory(ImageData *imgData)
{
    if (!imgData || imgData->is_allocated)
    {
        return false;
    }

    if (!initialized)
    {
        std::cerr << "CUDA device not properly initialized" << std::endl;
        return false;
    }

    int image_size = imgData->width * imgData->height * imgData->channels;

    // Check for potential memory size issues
    if (image_size <= 0)
    {
        std::cerr << "Invalid image dimensions" << std::endl;
        return false;
    }

    cudaError_t err = cudaMalloc(&imgData->device_data, image_size * sizeof(uint8_t));

    if (err != cudaSuccess)
    {
        std::cerr << "GPU memory allocation failed: " << cudaGetErrorString(err) << std::endl;
        imgData->device_data = nullptr;
        return false;
    }

    imgData->is_allocated = true;
    std::cout << "Allocated " << (image_size * sizeof(uint8_t) / 1024) << " KB on GPU" << std::endl;
    return true;
}

bool ImageProcessor::copyImageToGPU(ImageData *imgData)
{
    if (!imgData || !imgData->host_data || !imgData->device_data)
    {
        return false;
    }

    int image_size = imgData->width * imgData->height * imgData->channels;
    cudaError_t err = cudaMemcpy(imgData->device_data, imgData->host_data,
                                 image_size * sizeof(uint8_t), cudaMemcpyHostToDevice);

    if (err != cudaSuccess)
    {
        std::cerr << "Copy to GPU failed: " << cudaGetErrorString(err) << std::endl;
        return false;
    }

    std::cout << "Image copied to GPU" << std::endl;
    return true;
}

bool ImageProcessor::copyImageFromGPU(ImageData *imgData)
{
    if (!imgData || !imgData->host_data || !imgData->device_data)
    {
        return false;
    }

    int image_size = imgData->width * imgData->height * imgData->channels;
    cudaError_t err = cudaMemcpy(imgData->host_data, imgData->device_data,
                                 image_size * sizeof(uint8_t), cudaMemcpyDeviceToHost);

    if (err != cudaSuccess)
    {
        std::cerr << "Copy from GPU failed: " << cudaGetErrorString(err) << std::endl;
        return false;
    }

    std::cout << "Image copied from GPU" << std::endl;
    return true;
}

bool ImageProcessor::freeGPUMemory(ImageData *imgData)
{
    if (!imgData || !imgData->is_allocated || !imgData->device_data)
    {
        return false;
    }

    cudaError_t err = cudaFree(imgData->device_data);
    imgData->device_data = nullptr;
    imgData->is_allocated = false;

    if (err != cudaSuccess)
    {
        std::cerr << "GPU memory free failed: " << cudaGetErrorString(err) << std::endl;
        return false;
    }

    return true;
}

bool ImageProcessor::freeImageData(ImageData *imgData)
{
    if (!imgData)
    {
        return false;
    }

    if (imgData->is_allocated && imgData->device_data)
    {
        cudaFree(imgData->device_data);
    }

    if (imgData->host_data)
    {
        delete[] imgData->host_data;
    }

    delete imgData;
    return true;
}

bool ImageProcessor::histogramEqualization(ImageData *imgData)
{
    if (!imgData || !imgData->device_data)
    {
        return false;
    }

    int image_size = imgData->width * imgData->height * imgData->channels;

    // Allocate histogram on GPU
    int *d_histogram;
    cudaMalloc(&d_histogram, 256 * sizeof(int));
    cudaMemset(d_histogram, 0, 256 * sizeof(int));

    // Create temporary output buffer
    uint8_t *d_output;
    cudaMalloc(&d_output, image_size * sizeof(uint8_t));

    launchHistogramEqualization(imgData->device_data, d_output, d_histogram,
                                imgData->width, imgData->height, imgData->channels);

    // Copy result back
    cudaMemcpy(imgData->device_data, d_output, image_size * sizeof(uint8_t), cudaMemcpyDeviceToDevice);

    cudaFree(d_histogram);
    cudaFree(d_output);

    std::cout << "Histogram equalization applied" << std::endl;
    return true;
}

bool ImageProcessor::gaussianBlur(ImageData *imgData, float sigma)
{
    if (!imgData || !imgData->device_data)
    {
        return false;
    }

    int kernel_size;
    float *h_kernel = createGaussianKernel(sigma, kernel_size);

    float *d_kernel;
    cudaMalloc(&d_kernel, kernel_size * kernel_size * sizeof(float));
    cudaMemcpy(d_kernel, h_kernel, kernel_size * kernel_size * sizeof(float), cudaMemcpyHostToDevice);

    int image_size = imgData->width * imgData->height * imgData->channels;
    uint8_t *d_output;
    cudaMalloc(&d_output, image_size * sizeof(uint8_t));

    launchGaussianBlur(imgData->device_data, d_output, imgData->width, imgData->height,
                       imgData->channels, d_kernel, kernel_size);

    cudaMemcpy(imgData->device_data, d_output, image_size * sizeof(uint8_t), cudaMemcpyDeviceToDevice);

    cudaFree(d_kernel);
    cudaFree(d_output);
    delete[] h_kernel;

    std::cout << "Gaussian blur applied (sigma=" << sigma << ")" << std::endl;
    return true;
}

bool ImageProcessor::adjustBrightness(ImageData *imgData, float brightnessFactor)
{
    if (!imgData || !imgData->device_data)
    {
        return false;
    }

    int image_size = imgData->width * imgData->height * imgData->channels;
    uint8_t *d_output;
    cudaMalloc(&d_output, image_size * sizeof(uint8_t));

    launchBrightnessAdjustment(imgData->device_data, d_output, image_size, brightnessFactor);

    cudaMemcpy(imgData->device_data, d_output, image_size * sizeof(uint8_t), cudaMemcpyDeviceToDevice);
    cudaFree(d_output);

    std::cout << "Brightness adjusted (factor=" << brightnessFactor << ")" << std::endl;
    return true;
}

bool ImageProcessor::adjustContrast(ImageData *imgData, float contrastFactor)
{
    if (!imgData || !imgData->device_data)
    {
        return false;
    }

    int image_size = imgData->width * imgData->height * imgData->channels;
    uint8_t *d_output;
    cudaMalloc(&d_output, image_size * sizeof(uint8_t));

    launchContrastAdjustment(imgData->device_data, d_output, image_size, contrastFactor);

    cudaMemcpy(imgData->device_data, d_output, image_size * sizeof(uint8_t), cudaMemcpyDeviceToDevice);
    cudaFree(d_output);

    std::cout << "Contrast adjusted (factor=" << contrastFactor << ")" << std::endl;
    return true;
}

void ImageProcessor::printImageStats(const ImageData *imgData)
{
    printImageStatistics(imgData);
}
