#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <stdio.h>
#include <math.h>

// CUDA kernel for histogram equalization
__global__ void histogramEqualizationKernel(uint8_t *input, uint8_t *output, int *histogram, int width, int height, int channels)
{
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    int total_pixels = width * height * channels;

    if (idx < total_pixels)
    {
        int pixel_value = input[idx];
        output[idx] = pixel_value; // Placeholder - actual CDF application would go here
    }
}

// CUDA kernel for Gaussian Blur
__global__ void gaussianBlurKernel(uint8_t *input, uint8_t *output, int width, int height, int channels, float *kernel, int kernel_size)
{
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int c = blockIdx.z * blockDim.z + threadIdx.z;

    if (col < width && row < height && c < channels)
    {
        float sum = 0.0f;
        float kernel_sum = 0.0f;
        int offset = kernel_size / 2;

        for (int y = -offset; y <= offset; y++)
        {
            for (int x = -offset; x <= offset; x++)
            {
                int src_row = row + y;
                int src_col = col + x;

                // Handle boundary conditions
                if (src_row >= 0 && src_row < height && src_col >= 0 && src_col < width)
                {
                    int src_idx = (src_row * width + src_col) * channels + c;
                    int kernel_idx = (y + offset) * kernel_size + (x + offset);
                    sum += input[src_idx] * kernel[kernel_idx];
                    kernel_sum += kernel[kernel_idx];
                }
            }
        }

        int dst_idx = (row * width + col) * channels + c;
        output[dst_idx] = (uint8_t)fminf(fmaxf(sum / kernel_sum, 0.0f), 255.0f);
    }
}

// CUDA kernel for Brightness adjustment
__global__ void brightnessKernel(uint8_t *input, uint8_t *output, int size, float brightnessFactor)
{
    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    if (idx < size)
    {
        float value = (float)input[idx] * brightnessFactor;
        output[idx] = (uint8_t)fminf(fmaxf(value, 0.0f), 255.0f);
    }
}

// CUDA kernel for Contrast adjustment
__global__ void contrastKernel(uint8_t *input, uint8_t *output, int size, float contrastFactor)
{
    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    if (idx < size)
    {
        float value = ((float)input[idx] - 128.0f) * contrastFactor + 128.0f;
        output[idx] = (uint8_t)fminf(fmaxf(value, 0.0f), 255.0f);
    }
}

// Host function to launch histogram equalization
extern "C" void launchHistogramEqualization(uint8_t *d_input, uint8_t *d_output, int *d_histogram, int width, int height, int channels)
{
    int block_size = 256;
    int total_pixels = width * height * channels;
    int grid_size = (total_pixels + block_size - 1) / block_size;

    histogramEqualizationKernel<<<grid_size, block_size>>>(d_input, d_output, d_histogram, width, height, channels);
    cudaDeviceSynchronize();
}

// Host function to launch Gaussian Blur
extern "C" void launchGaussianBlur(uint8_t *d_input, uint8_t *d_output, int width, int height, int channels, float *d_kernel, int kernel_size)
{
    dim3 block(16, 16, 1);
    dim3 grid((width + block.x - 1) / block.x, (height + block.y - 1) / block.y, channels);

    gaussianBlurKernel<<<grid, block>>>(d_input, d_output, width, height, channels, d_kernel, kernel_size);
    cudaDeviceSynchronize();
}

// Host function to launch Brightness adjustment
extern "C" void launchBrightnessAdjustment(uint8_t *d_input, uint8_t *d_output, int size, float brightnessFactor)
{
    int block_size = 256;
    int grid_size = (size + block_size - 1) / block_size;

    brightnessKernel<<<grid_size, block_size>>>(d_input, d_output, size, brightnessFactor);
    cudaDeviceSynchronize();
}

// Host function to launch Contrast adjustment
extern "C" void launchContrastAdjustment(uint8_t *d_input, uint8_t *d_output, int size, float contrastFactor)
{
    int block_size = 256;
    int grid_size = (size + block_size - 1) / block_size;

    contrastKernel<<<grid_size, block_size>>>(d_input, d_output, size, contrastFactor);
    cudaDeviceSynchronize();
}

// Check CUDA errors
void checkCudaError(cudaError_t error, const char *msg)
{
    if (error != cudaSuccess)
    {
        fprintf(stderr, "CUDA Error: %s - %s\n", msg, cudaGetErrorString(error));
    }
}
