# sosoascii

> A lightweight terminal-based ASCII art converter written in C++.

## Overview

sosoascii is an open-source command-line tool
that converts images into ASCII art.

This project was created to explore C++ programming,
image processing, and terminal-based applications.

## Features

- Image loading
- RGB to grayscale conversion
- Adaptive image resizing
- Aspect ratio correction
- Area-based average sampling
- ASCII character mapping

## Installation

Clone the repository:

```bash
git clone https://github.com/SOSO-sama/sosoascii.git
cd sosoascii
```

Compile the program:

```bash
clang++ main.cpp -o sosoascii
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

## How It Works

1. Load the original image.
2. Calculate the target image dimensions.
3. Convert RGB values to grayscale.
4. Calculate the average grayscale of each region.
5. Map grayscale values to ASCII characters.
6. Display the result in the terminal.

## Dependencies

- C++
- stb_image

## Roadmap

- [x] Image loading
- [x] Grayscale conversion
- [x] ASCII character mapping
- [x] Adaptive image resizing
- [ ] Automatic terminal width detection
- [ ] Command-line arguments
- [ ] Export ASCII art to text files

## Author

Developed by [SOSO-sama](https://github.com/SOSO-sama).
