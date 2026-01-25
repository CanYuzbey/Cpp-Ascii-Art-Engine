#include <iostream>
#include <string>
#include <vector>
#include "AsciiConverter.h"
#include "../lib/stb_image.h"

int main(int argc, char* argv[]) {
    // Expected arguments: ./ascii_art <input.jpg> <output.txt> [width]
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <input_image_path> <output_text_path> [width]" << std::endl;
        return 1;
    }

    std::string inputPath = argv[1];
    std::string outputPath = argv[2];
    int width = 80; // Default width

    // stbi_set_flip_vertically_on_load(0); // Optional: ensure no flipping

    if (argc >= 4) {
        try {
            width = std::stoi(argv[3]);
        } catch (const std::exception& e) {
            std::cerr << "Invalid width argument: " << argv[3] << ". Using default 80." << std::endl;
            width = 80;
        }
    }

    AsciiConverter converter;
    if (!converter.loadImage(inputPath)) {
        return 1; // logical error already printed in loadImage
    }

    converter.resize(width);
    converter.convert();
    
    // Print to console
    converter.printToConsole();

    // Save to file
    converter.saveToFile(outputPath);

    std::cout << "\n\nSuccessfully saved ASCII art to " << outputPath << std::endl;

    return 0;
}
