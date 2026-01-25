# C++ High-Performance ASCII Art Engine

![License](https://img.shields.io/badge/license-MIT-blue.svg) ![Language](https://img.shields.io/badge/language-C%2B%2B17-blue.svg) ![Platform](https://img.shields.io/badge/platform-CLI-orange.svg)

A high-performance, command-line interface (CLI) tool written in C++17 that converts images into ASCII art with professional-grade accuracy.

## Algorithm

This engine moves beyond simple pixel averaging to deliver superior visual fidelity:

1.  **Perceived Luminance Mapping**: Instead of standard averaging, we use the Rec. 709 luminance formula to match human color perception:
    $$L = 0.2126R + 0.7152G + 0.0722B$$
    This ensures that colors like green appear brightly (as they do to the eye) while blues appear darker.

2.  **Aspect Ratio Correction**: Terminal characters are typically non-square (taller than they are wide). To prevent the output image from looking stretched, the engine automatically downsamples vertical pixels to compensate for the font aspect ratio.

3.  **Automatic Contrast Normalization**: The pixel data is dynamically stretched to utilize the full range of the density character set, ensuring deep blacks and bright whites regardless of the input image's lighting.

## Usage

Build the project using the included Makefile:

```bash
make
```

Run the engine:

```bash
./ascii_engine <input_image> <output_file> [width]
```

**Example:**

```bash
./ascii_engine examples/car.png examples/car.txt 100
```

## Gallery

| Original Input | ASCII Output (Screenshot) |
| :---: | :---: |
| ![Car](examples/car.png) | *[Paste Screenshot Here]* |
| ![Flower](examples/flower.png) | *[Paste Screenshot Here]* |
| ![House](examples/house.png) | *[Paste Screenshot Here]* |

> **Note on Screenshots:** For the best viewing experience on GitHub, we recommend taking a screenshot of your terminal output and using that in the gallery, rather than pasting raw text, to ensure consistent rendering across different screen sizes.
