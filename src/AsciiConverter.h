#ifndef ASCII_CONVERTER_H
#define ASCII_CONVERTER_H

#include <string>
#include <vector>
#include <cstdint>

class AsciiConverter {
public:
    AsciiConverter();
    ~AsciiConverter();

    bool loadImage(const std::string& path);
    void resize(int targetWidth);
    void convert();
    void saveToFile(const std::string& path);
    void printToConsole();

private:
    void toGrayscale();

    int width, height, channels;
    std::vector<uint8_t> pixelData; // Stores grayscale data after processing
    std::string asciiArt;
    
    // Simple density string (Version 2)
    const std::string density = " .:-=+*#%@"; 
 

};

#endif // ASCII_CONVERTER_H
