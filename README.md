
# sosoascii

> A lightweight, open-source, terminal-based ASCII art converter written in C++.

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Standard](https://img.shields.io/badge/Standard-C%2B%2B17-purple)
![Status](https://img.shields.io/badge/Status-In%20Development-orange)

## Overview

sosoascii is an open-source command-line tool that converts images into ASCII art using image processing algorithms.

This project was created to explore C++ programming, digital image processing, memory management, modular software architecture, and terminal-based application development.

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
- Real-time terminal output
- ASCII art export to text files
- Basic file overwrite protection
- Input validation and error handling

## Installation

### Requirements

- C++17 or later
- Clang or GCC
- Git

### Clone the Repository

```bash
git clone https://github.com/SOSO-sama/sosoascii.git
cd sosoascii
```

### Build with Clang

```bash
clang++ -std=c++17 -Wall -Wextra main.cpp grayscale.cpp -o sosoascii
```

### Build with GCC

```bash
g++ -std=c++17 -Wall -Wextra main.cpp grayscale.cpp -o sosoascii
```

## Usage

Run the program:

```bash
./sosoascii
```

Enter the path of your image:

```text
Enter image path: example.png
```

Enter the desired ASCII art width:

```text
Enter target width: 100
```

The program will process the image and display the generated ASCII art in the terminal.

### Export ASCII Art

After generating the ASCII art, the program will ask whether you want to save the result:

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

The image processing pipeline consists of the following stages:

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
Gray = 0.299R + 0.587G + 0.114B
$$

### 2. Area-based Average Sampling

The original image is divided into rectangular regions.

The average grayscale value of each region is calculated to represent a single ASCII character.

$$
G_{avg} = \frac{1}{N}\sum_{i=1}^{N}G_i
$$

This method preserves more image information than selecting a single pixel from each region.

### 3. Aspect Ratio Correction

Terminal characters are generally taller than they are wide.

An aspect ratio correction factor is used to reduce visual distortion.

$$
H_{target} =
\frac{H_{original}}{W_{original}}
\times W_{target}
\times 0.5
$$

### 4. Linear Contrast Stretching

The grayscale values are mapped from their original range to the full range of 0–255.

$$
G_{scaled} =
\frac{G-G_{min}}{G_{max}-G_{min}}
\times 255
$$

If all grayscale values are identical, the original values are preserved to avoid division by zero.

### 5. ASCII Character Mapping

The grayscale values are mapped to the following character set:

```text
@%#*+=-:. 
```

Each character represents a different visual density.

$$
Index = \left\lfloor\frac{G_{scaled}\times 9}{255}\right\rfloor
$$

## Project Structure

```text
sosoascii/
├── include/
│   ├── stb_image.h
│   └── grayscale.h
├── main.cpp
├── grayscale.cpp
└── README.md
```

| File | Description |
| --- | --- |
| main.cpp | Main program and processing workflow |
| grayscale.h | Grayscale conversion function declarations |
| grayscale.cpp | Grayscale conversion implementation |
| stb_image.h | Third-party image decoding library |

The project is currently transitioning from a single-file implementation to a modular C++ architecture.

## Dependencies

- C++17 Standard Library
- [stb_image](https://github.com/nothings/stb)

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
- [x] Export ASCII art to text files
- [x] Basic file overwrite protection

### Software Architecture

- [x] Function encapsulation
- [x] Grayscale conversion module
- [x] Multi-file compilation
- [ ] Image sampling module
- [ ] Contrast processing module
- [ ] ASCII rendering module
- [ ] File export module
- [ ] Improved resource management
- [ ] CMake build system
- [ ] Automated testing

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

This project is under active development.

The current development focus is modular software architecture, code readability, maintainability, and image processing algorithms.

## Author

Developed by [SOSO-sama](https://github.com/SOSO-sama).

Composer · Developer · Researcher · Linux Enthusiast
