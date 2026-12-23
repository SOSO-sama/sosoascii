# sosoascii

> A lightweight, open-source, terminal-based ASCII art converter written in C++.

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Standard](https://img.shields.io/badge/Standard-C%2B%2B17-purple)
![Build](https://img.shields.io/badge/Build-CMake-064F8C)
![Status](https://img.shields.io/badge/Status-In%20Development-orange)

## Overview

**sosoascii** is a lightweight, open-source command-line application that converts images into ASCII art using digital image processing algorithms.

The project is written in C++17 and organized into independent functional modules, with CMake providing a structured build system.

This project was created to explore C++ programming, digital image processing, memory management, software architecture, and terminal-based application development.

## Features

- Image loading using stb_image
- RGB to grayscale conversion
- User-defined output width
- Adaptive image resizing
- Character aspect ratio correction
- Area-based average sampling
- Automatic grayscale range detection
- Linear contrast stretching
- ASCII character mapping
- Terminal-based ASCII art preview
- ASCII art export to text files
- Basic file overwrite protection
- Input validation and error handling
- Modular C++ architecture
- CMake build configuration

## Installation

### Requirements

- C++17-compatible compiler (Clang or GCC)
- CMake 3.16 or later
- Git
- A supported build tool, such as Make or Ninja

### Clone the Repository

```bash
git clone https://github.com/SOSO-sama/sosoascii.git
cd sosoascii
```

### Build with CMake

Configure the project:

```bash
cmake -S . -B build
```

Compile the project:

```bash
cmake --build build
```

Run the application:

```bash
./build/sosoascii
```

The commands above assume a Unix-like environment and a single-configuration build system.

### Manual Compilation

Alternatively, the project can be compiled directly using Clang:

```bash
clang++ -std=c++17 -Wall -Wextra main.cpp grayscale.cpp sampling.cpp contrast.cpp ascii.cpp file.cpp -o sosoascii
```

Or GCC:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp grayscale.cpp sampling.cpp contrast.cpp ascii.cpp file.cpp -o sosoascii
```

Run the manually compiled executable:

```bash
./sosoascii
```

## Usage

Launch the application:

```bash
./build/sosoascii
```

Enter the path of your image:

```text
Enter image path: example.png
```

Enter the desired ASCII art width:

```text
Enter target width: 100
```

The program processes the image and displays the generated ASCII art in the terminal.

### Export ASCII Art

After generating the ASCII art, the program asks whether you want to save the result:

```text
Do you want to save this file?
yes or no: yes
```

Enter the output file path:

```text
Enter save path: output.txt
```

If the file is successfully saved:

```text
File saved successfully.
Save path: output.txt
```

The program performs basic safety checks before creating the output file, including checking for existing files and preventing direct overwriting of the source image.

## How It Works

### Image Processing Pipeline

```text
Original Image
      |
      v
Image Loading
      |
      v
Target Dimension Calculation
      |
      v
RGB to Grayscale Conversion
      |
      v
Area-based Average Sampling
      |
      v
Grayscale Range Detection
      |
      v
Linear Contrast Stretching
      |
      v
ASCII Character Mapping
      |
      v
Terminal Preview
      |
      v
Optional TXT Export
```

### 1. Grayscale Conversion

Each RGB pixel is converted into a grayscale value using a weighted conversion formula:

$$
G = 0.299R + 0.587G_{\mathrm{channel}} + 0.114B
$$

This weighted conversion approximates the relative contribution of red, green, and blue channels to perceived brightness.

### 2. Area-based Average Sampling

The original image is divided into rectangular regions according to the target output dimensions.

The average grayscale value of each region is calculated to represent a single ASCII character.

$$
G_{\mathrm{avg}} = \frac{1}{N}\sum_{i=1}^{N}G_i
$$

Region boundaries are calculated using proportional integer coordinates:

$$
x_{\mathrm{start}} =
\left\lfloor
\frac{xW_{\mathrm{original}}}{W_{\mathrm{target}}}
\right\rfloor
$$

$$
x_{\mathrm{end}} =
\left\lfloor
\frac{(x+1)W_{\mathrm{original}}}{W_{\mathrm{target}}}
\right\rfloor
$$

The same principle is applied to the vertical axis.

Area-based averaging reduces the loss of regional brightness information compared with selecting a single pixel from each region.

### 3. Aspect Ratio Correction

Terminal characters are generally taller than they are wide.

An empirical aspect ratio correction factor is used to reduce visual distortion.

$$
H_{\mathrm{target}} =
\frac{H_{\mathrm{original}}}{W_{\mathrm{original}}}
\times W_{\mathrm{target}}
\times 0.5
$$

The calculated target height is converted to an integer and constrained to a minimum value of one.

### 4. Linear Contrast Stretching

The grayscale values are mapped from their original range to the full range of 0–255.

$$
G_{\mathrm{scaled}} =
\frac{G-G_{\mathrm{min}}}
{G_{\mathrm{max}}-G_{\mathrm{min}}}
\times 255
$$

If all grayscale values are identical, the original values are preserved to avoid division by zero.

### 5. ASCII Character Mapping

The grayscale values are mapped to the following character set:

```text
@%#*+=-:. 
```

The characters are arranged approximately from higher to lower visual density, ending with a space character.

$$
Index =
\left\lfloor
\frac{G_{\mathrm{scaled}}\times 9}{255}
\right\rfloor
$$

The resulting characters are assembled into a string, with newline characters inserted according to the target output width.

## Software Architecture

The application is organized into independent modules, each responsible for a specific stage of the processing pipeline.

```text
                  main.cpp
                      |
                      v
               sampling.cpp
                      |
                      v
              grayscale.cpp

        Sampled Grayscale Values
                      |
                      v
               contrast.cpp
                      |
                      v
                 ascii.cpp
                      |
                      v
                 ASCII Art
                  /      \
                 v        v
              Terminal  file.cpp
```

This modular architecture separates image processing, ASCII generation, file operations, and user interaction.

## Project Structure

```text
sosoascii/
├── include/
│   ├── stb_image.h
│   ├── grayscale.h
│   ├── sampling.h
│   ├── contrast.h
│   ├── ascii.h
│   └── file.h
├── main.cpp
├── grayscale.cpp
├── sampling.cpp
├── contrast.cpp
├── ascii.cpp
├── file.cpp
├── CMakeLists.txt
├── .gitignore
└── README.md
```

The `build/` directory is generated locally by CMake and is not part of the source code structure.

### Module Responsibilities

| Module | Responsibility |
| --- | --- |
| `main.cpp` | User interaction and application workflow |
| `grayscale.cpp` | RGB to grayscale conversion |
| `sampling.cpp` | Area-based average sampling |
| `contrast.cpp` | Grayscale range detection and contrast stretching |
| `ascii.cpp` | ASCII character mapping and string generation |
| `file.cpp` | Text file export and basic overwrite protection |
| `include/` | Function declarations and third-party headers |
| `CMakeLists.txt` | Project configuration and build management |

## Dependencies

- C++17 Standard Library
- [stb_image](https://github.com/nothings/stb) — image loading and decoding
- [CMake](https://cmake.org/) — build system configuration

The application does not require a graphical user interface or an external image processing framework.

## Roadmap

### Core Features

- [x] Image loading
- [x] RGB to grayscale conversion
- [x] Adaptive image resizing
- [x] Aspect ratio correction
- [x] Area-based average sampling
- [x] Grayscale range detection
- [x] Linear contrast stretching
- [x] ASCII character mapping
- [x] Terminal preview
- [x] ASCII art export to text files
- [x] Basic file overwrite protection

### Software Architecture

- [x] Function encapsulation
- [x] Multi-file compilation
- [x] Grayscale conversion module
- [x] Image sampling module
- [x] Contrast processing module
- [x] ASCII rendering module
- [x] File export module
- [x] Initial CMake build configuration
- [ ] Improved resource management (RAII)
- [ ] Cross-platform build verification
- [ ] Automated testing
- [ ] Continuous integration
- [ ] Release packaging

### Future Features

- [ ] Command-line arguments
- [ ] Automatic terminal width detection
- [ ] Custom ASCII character sets
- [ ] Multiple grayscale algorithms
- [ ] Multiple sampling algorithms
- [ ] Braille character rendering
- [ ] Colored ASCII art
- [ ] Dithering algorithms
- [ ] Improved file overwrite protection
- [ ] Performance optimization

## Development Status

The initial core implementation and modular architecture are in place.

The project will continue to evolve gradually, with future development focusing on image processing algorithms, software architecture, performance, portability, and usability.

sosoascii serves as both a practical terminal utility and an ongoing exploration of modern C++ software development.

## Author

Developed by [SOSO-sama](https://github.com/SOSO-sama).

Composer · Developer · Researcher · Linux Enthusiast