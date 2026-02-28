#include "image_processor.h"
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <chrono>

// Forward declarations
extern ImageData *generateTestImage(int width, int height, int channels);

void printUsage(const char *program_name)
{
    std::cout << "Usage: " << program_name << " [options]\n\n";
    std::cout << "Options:\n";
    std::cout << "  --help              Show this help message\n";
    std::cout << "  --input DIR         Input directory with images (default: data/input)\n";
    std::cout << "  --output DIR        Output directory for processed images (default: data/output)\n";
    std::cout << "  --operation OP      Operation to perform:\n";
    std::cout << "                      - brightness (default, factor: 0-3.0)\n";
    std::cout << "                      - contrast (factor: 0-3.0)\n";
    std::cout << "                      - blur (sigma: 0.5-5.0)\n";
    std::cout << "                      - histogram\n";
    std::cout << "  --factor F          Factor for operation (default: 1.5)\n";
    std::cout << "  --test              Generate and process test images\n";
    std::cout << "  --generate N        Generate N random test images\n";
}

int main(int argc, char *argv[])
{
    std::string input_dir = "data/input";
    std::string output_dir = "data/output";
    std::string operation = "brightness";
    float factor = 1.5f;
    bool generate_test = false;
    int num_test_images = 0;

    // Parse command line arguments
    for (int i = 1; i < argc; i++)
    {
        std::string arg = argv[i];

        if (arg == "--help")
        {
            printUsage(argv[0]);
            return 0;
        }
        else if (arg == "--input" && i + 1 < argc)
        {
            input_dir = argv[++i];
        }
        else if (arg == "--output" && i + 1 < argc)
        {
            output_dir = argv[++i];
        }
        else if (arg == "--operation" && i + 1 < argc)
        {
            operation = argv[++i];
        }
        else if (arg == "--factor" && i + 1 < argc)
        {
            factor = std::stof(argv[++i]);
        }
        else if (arg == "--test")
        {
            generate_test = true;
            num_test_images = 100;
        }
        else if (arg == "--generate" && i + 1 < argc)
        {
            generate_test = true;
            num_test_images = std::stoi(argv[++i]);
        }
    }

    std::cout << "==============================================\n";
    std::cout << "     CUDA Image Processing Tool v1.0\n";
    std::cout << "==============================================\n\n";

    // Create processor instance
    ImageProcessor processor;

    std::vector<ImageData *> images;

    // Generate test images if requested
    if (generate_test)
    {
        std::cout << "Generating " << num_test_images << " test images...\n"
                  << std::endl;

        std::vector<std::pair<int, int>> image_sizes = {
            {256, 256},
            {512, 512},
            {1024, 1024},
            {128, 256},
            {640, 480}};

        for (int i = 0; i < num_test_images; i++)
        {
            int w = image_sizes[i % image_sizes.size()].first;
            int h = image_sizes[i % image_sizes.size()].second;
            ImageData *img = generateTestImage(w, h, 3);
            if (img)
            {
                images.push_back(img);
                processor.printImageStats(img);
            }
        }
    }
    else
    {
        // Load images from input directory
        std::cout << "Loading images from: " << input_dir << "\n"
                  << std::endl;

        try
        {
            if (!std::filesystem::exists(input_dir))
            {
                std::cout << "Input directory does not exist: " << input_dir << std::endl;
                std::cout << "Generating 3 test images for demonstration...\n"
                          << std::endl;

                std::vector<std::pair<int, int>> image_sizes = {
                    {256, 256},
                    {512, 512},
                    {1024, 1024},
                    {128, 256},
                    {640, 480}};

                for (int i = 0; i < 100; i++)
                {
                    int w = image_sizes[i % image_sizes.size()].first;
                    int h = image_sizes[i % image_sizes.size()].second;
                    ImageData *img = generateTestImage(w, h, 3);
                    if (img)
                    {
                        images.push_back(img);
                        processor.printImageStats(img);
                    }
                }
            }
            else
            {
                int image_count = 0;
                for (const auto &entry : std::filesystem::directory_iterator(input_dir))
                {
                    std::string filename = entry.path().filename().string();
                    std::string ext = entry.path().extension().string();

                    if (ext == ".ppm" || ext == ".pgm")
                    {
                        ImageData *img = processor.loadImage(entry.path().string());
                        if (img)
                        {
                            images.push_back(img);
                            processor.printImageStats(img);
                            image_count++;
                        }
                    }
                }

                if (image_count == 0)
                {
                    std::cout << "No PPM/PGM images found in " << input_dir << std::endl;
                    std::cout << "Generating 3 test images for demonstration...\n"
                              << std::endl;

                    std::vector<std::pair<int, int>> image_sizes = {
                        {256, 256},
                        {512, 512},
                        {1024, 1024},
                        {128, 256},
                        {640, 480}};

                    for (int i = 0; i < 100; i++)
                    {
                        int w = image_sizes[i % image_sizes.size()].first;
                        int h = image_sizes[i % image_sizes.size()].second;
                        ImageData *img = generateTestImage(w, h, 3);
                        if (img)
                        {
                            images.push_back(img);
                            processor.printImageStats(img);
                        }
                    }
                }
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error reading directory: " << e.what() << std::endl;
        }
    }

    if (images.empty())
    {
        std::cerr << "No images to process" << std::endl;
        return 1;
    }

    std::cout << "Total images loaded: " << images.size() << "\n"
              << std::endl;

    // Create output directory
    try
    {
        std::filesystem::create_directories(output_dir);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error creating output directory: " << e.what() << std::endl;
    }

    // Process images on GPU
    std::cout << "==============================================\n";
    std::cout << "  Processing " << images.size() << " images with " << operation << " operation\n";
    std::cout << "==============================================\n\n";

    auto start_time = std::chrono::high_resolution_clock::now();

    int successful_count = 0;

    for (size_t i = 0; i < images.size(); i++)
    {
        ImageData *img = images[i];

        std::cout << "Processing image " << (i + 1) << "/" << images.size();
        std::cout << " (" << img->width << "x" << img->height << ")\n";

        // Allocate GPU memory
        if (!processor.allocateGPUMemory(img))
        {
            std::cerr << "Failed to allocate GPU memory for image " << (i + 1) << std::endl;
            continue;
        }

        // Copy to GPU
        if (!processor.copyImageToGPU(img))
        {
            std::cerr << "Failed to copy image to GPU" << std::endl;
            processor.freeGPUMemory(img);
            continue;
        }

        // Apply operation
        bool success = false;
        if (operation == "brightness")
        {
            success = processor.adjustBrightness(img, factor);
        }
        else if (operation == "contrast")
        {
            success = processor.adjustContrast(img, factor);
        }
        else if (operation == "blur")
        {
            success = processor.gaussianBlur(img, factor);
        }
        else if (operation == "histogram")
        {
            success = processor.histogramEqualization(img);
        }
        else
        {
            std::cerr << "Unknown operation: " << operation << std::endl;
            processor.freeGPUMemory(img);
            continue;
        }

        if (!success)
        {
            std::cerr << "Failed to apply operation on image " << (i + 1) << std::endl;
            processor.freeGPUMemory(img);
            continue;
        }

        // Copy from GPU
        if (!processor.copyImageFromGPU(img))
        {
            std::cerr << "Failed to copy image from GPU" << std::endl;
            processor.freeGPUMemory(img);
            continue;
        }

        // Free GPU memory
        processor.freeGPUMemory(img);

        // Save processed image
        std::string output_filename = output_dir + "/processed_" + std::to_string(i + 1) + ".ppm";
        if (processor.saveImage(img, output_filename))
        {
            processor.printImageStats(img);
            successful_count++;
        }

        std::cout << std::endl;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    // Print summary
    std::cout << "==============================================\n";
    std::cout << "  Processing Complete\n";
    std::cout << "==============================================\n";
    std::cout << "Total images: " << images.size() << std::endl;
    std::cout << "Successfully processed: " << successful_count << std::endl;
    std::cout << "Total time: " << duration.count() << " ms" << std::endl;
    std::cout << "Average time per image: " << (duration.count() / (double)images.size()) << " ms\n"
              << std::endl;

    // Cleanup
    for (ImageData *img : images)
    {
        processor.freeImageData(img);
    }

    std::cout << "Output saved to: " << output_dir << std::endl;

    return 0;
}
