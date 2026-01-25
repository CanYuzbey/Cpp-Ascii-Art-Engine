#include "AsciiConverter.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cmath>

#define STB_IMAGE_IMPLEMENTATION
#include "../lib/stb_image.h"

AsciiConverter::AsciiConverter() : width(0), height(0), channels(0) {}

AsciiConverter::~AsciiConverter() {
    // No explicit cleanup needed for std::vector.
    // stbi_load returns a pointer that we'll need to free if we kept it, 
    // but we copy data to vector.
    // However, if we keep the original raw pointer we need to free it.
    // Let's adjust loadImage to free the stbi data immediately after copying or processing.
}

bool AsciiConverter::loadImage(const std::string& path) {
    int w, h, c;
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &c, 0);

    if (!data) {
        std::cerr << "Failed to load image: " << path << std::endl;
        return false;
    }

    width = w;
    height = h;
    channels = c;

    // Convert to grayscale immediately to simplify subsequent steps (or keep raw and convert later)
    // We'll store it in pixelData.
    // Initial pixelData size matching the loaded image.
    // However, toGrayscale logic implies we might want to do it step by step.
    // Let's copy raw data first or just process it here.
    // The prompt asks for a separate toGrayscale() method.
    // So we will copy the raw data into a temporary buffer or just handle it.

    // Better approach:
    // 1. We have raw RGB(A) data derived from stbi_load.
    // 2. We want to end up with a grayscale vector.
    
    // Let's create a temporary vector for the raw data to pass to toGrayscale-like logic,
    // OR, we can just process `data` directly in toGrayscale if we pass `data` to it?
    // But `toGrayscale` is a member method.
    // Let's store the raw data in `pixelData` temporarily? No, `pixelData` is `uint8_t`.
    // If we assume `pixelData` holds the WORKING image, we can start with it being the raw data (flattened).

    // Let's just do the grayscale conversion HERE using the raw pointer, OR store the raw pointer?
    // Storing the raw pointer risks leaks if not careful.
    // Let's perform toGrayscale logic on the raw buffer and store the result in `pixelData`.
    // But the prompt specifically asks for `toGrayscale()` method.
    // So maybe `loadImage` loads raw, then `toGrayscale` processes.
    
    // We will allocate pixelData to store the processed grayscale image. 
    // Wait, if toGrayscale is a separate step, where is the RGB data stored?
    // We can store the raw RGB data in `pixelData` first (size w*h*c), then `toGrayscale` converts it to size w*h.
    
    pixelData.assign(data, data + (w * h * c));
    stbi_image_free(data); // Free the raw stbi buffer as we have a copy.
    
    // Now call toGrayscale to convert the data in-place or to a new buffer.
    toGrayscale();

    return true;
}

void AsciiConverter::toGrayscale() {
    std::vector<uint8_t> grayData;
    grayData.reserve(width * height);

    // Assuming we have stored raw data in pixelData in loadImage.
    // We need to iterate based on channels.
    for (size_t i = 0; i < pixelData.size(); i += channels) {
        // Safe check
        if (i + channels > pixelData.size()) break;

        float r = static_cast<float>(pixelData[i]);
        float g = static_cast<float>(pixelData[i + 1]);
        float b = static_cast<float>(pixelData[i + 2]); // Assuming at least 3 channels.
        
        // If 1 channel (already grayscale equivalent) or 2 (gray + alpha), handle accordingly.
        // Usually stbi_load loads requested channels or default. 
        // We didn't force channels in stbi_load.
        
        if (channels >= 3) {
            // Rec 709 standard luminance
            uint8_t gray = static_cast<uint8_t>(0.2126f * r + 0.7152f * g + 0.0722f * b);
            grayData.push_back(gray);
        } else if (channels == 1 || channels == 2) {
             // Already gray
            grayData.push_back(pixelData[i]);
        }
    }
    
    pixelData = std::move(grayData);
    channels = 1; // Now it is effectively 1 channel.
}

void AsciiConverter::resize(int targetWidth) {
    if (width == 0 || height == 0) return;

    // Aspect ratio correction: terminal fonts are approx 2x taller than wide.
    // So we need to scale height by 0.5 relative to width scaling? 
    // Or rather, we effectively sample every 2nd row if we want to maintain visual aspect ratio?
    // Let's calculate target Height.
    // original_aspect = w / h
    // target_aspect = target_w / target_h (in characters)
    // visual_target_aspect = (target_w * char_w) / (target_h * char_h)
    // char_h approx 2 * char_w
    // visual_target_aspect = target_w / (target_h * 2)
    // We want visual_target_aspect == original_aspect
    // target_w / (target_h * 2) = w / h
    // target_h = (target_w * h) / (2 * w)

    int targetHeight = (static_cast<double>(targetWidth) * height) / (2.0 * width);
    if (targetHeight < 1) targetHeight = 1;

    std::vector<uint8_t> resizedData;
    resizedData.reserve(targetWidth * targetHeight);

    // Simple nearest neighbor or bilinear. Nearest neighbor is cleaner for ASCII.
    // We are downsampling significantly often.
    // Let's use simple box sampling/averaging for better quality, or just nearest neighbor for simplicity/performance.
    // Given "High performance", nearest neighbor is fastest. Averaging is better quality.
    // Let's stick to a robust sampling method.
    
    double x_ratio = width / (double)targetWidth;
    double y_ratio = height / (double)targetHeight;

    for (int i = 0; i < targetHeight; i++) {
        for (int j = 0; j < targetWidth; j++) {
            // Nearest Neighbor (Version 2 - Sharp and Clean)
            int px = static_cast<int>(std::floor(j * x_ratio));
            int py = static_cast<int>(std::floor(i * y_ratio));
            
            if (px >= width) px = width - 1;
            if (py >= height) py = height - 1;

            resizedData.push_back(pixelData[py * width + px]);
        }
    }

    pixelData = std::move(resizedData);
    width = targetWidth;
    height = targetHeight;
}

void AsciiConverter::convert() {
    asciiArt.clear();
    asciiArt.reserve(width * height + height); // + height for newlines

    // Density string length
    // ".-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@"
    // Length is 92.
    // map pixel (0-255) to index (0-91).
    // index = pixel * (91 / 255.0)

    if (pixelData.empty()) return;

    // Contrast Normalization (Auto-Levels)
    // Find min and max pixel intensity in the resized image
    uint8_t minVal = 255;
    uint8_t maxVal = 0;
    for (uint8_t val : pixelData) {
        if (val < minVal) minVal = val;
        if (val > maxVal) maxVal = val;
    }
    
    // Calculate range
    float range = (maxVal - minVal > 0) ? (float)(maxVal - minVal) : 1.0f;

    const int maxIdx = density.length() - 1;

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            uint8_t val = pixelData[i * width + j];
            
            // Normalize val to 0-255 range based on image dynamic range (Auto-Levels)
            float normalized = ((float)val - minVal) / range;
            
            // Contrast Boost (Slightly higher)
            // Center around 0.5, scale by 1.5, then shift back
            float contrast = 1.5f;
            float boosted = (normalized - 0.5f) * contrast + 0.5f;
            
            // Clamp
            if (boosted < 0.0f) boosted = 0.0f;
            if (boosted > 1.0f) boosted = 1.0f;

            int idx = static_cast<int>(boosted * maxIdx);
            if (idx < 0) idx = 0;
            if (idx > maxIdx) idx = maxIdx;
            
            asciiArt += density[idx];
        }
        asciiArt += '\n';
    }
}

void AsciiConverter::saveToFile(const std::string& path) {
    std::ofstream outFile(path);
    if (outFile.is_open()) {
        outFile << asciiArt;
        outFile.close();
    } else {
        std::cerr << "Unable to save to file: " << path << std::endl;
    }
}

void AsciiConverter::printToConsole() {
    std::cout << asciiArt;
}
