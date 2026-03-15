# Image Transform Matcher — C++

> A C++ command-line tool that identifies transformed (rotated/flipped) images by matching statistical fingerprints against a known-image database.

---

## Overview

Given a directory of **unknown images** and a **TSV database** of known images (with precomputed statistics), this tool identifies which known image each unknown file corresponds to — even when the unknown image has been rotated or mirrored.

It supports both **grayscale** and **RGB** images, and handles all 8 standard dihedral transformations (4 rotations × 2 mirror states).

```
Unknown images/               Known database (TSV)
  img_A.bmp                   filename  mean  variance  hash
  img_B.bmp         ──────►   cat.bmp   128.3  412.1   0xABCD...
  img_C.bmp                   dog.bmp    94.7  318.5   0x1234...
       │
       ▼
  Generate 8 transform variants per unknown image
       │
       ▼
  Match statistics (mean, variance, perceptual hash)
       │
       ▼
  Output: img_A.bmp → cat.bmp (rotation: 90°, mirror: no)
```

---

## Features

- Supports **grayscale** (1-channel) and **RGB** (3-channel) BMP images
- Generates all **8 dihedral transform variants** per query image
- Matches by mean, variance, and a lightweight perceptual hash
- Handles **4-byte word-aligned** memory layout (little-endian)
- Clean OOP design: `Image` → `GrayscaleImage` / `RGB_Image`, `Statistics`

---

## Build

```bash
g++ -std=c++17 -O2 -o search src/search.cpp src/image.cpp src/rgb_image.cpp src/statistics.cpp
```

Or with CMake:

```bash
mkdir build && cd build
cmake .. && make
```

---

## Usage

```bash
./search <database.tsv> <unknown_images_dir/>

# Example
./search data/known_images/database.tsv data/unknown/
```

### TSV Format

```
filename    mean    variance    hash
cat.bmp     128.34  412.10      a3f2c1d4
dog.bmp     94.72   318.50      b7e9a021
```

---

## Directory Structure

```
cpp_image_search/
├── src/
│   ├── search.cpp          # Main: load DB, match unknowns
│   ├── image.cpp           # Base Image class (grayscale)
│   ├── rgb_image.cpp       # RGB_Image subclass
│   └── statistics.cpp      # Mean, variance, hash computation
├── include/
│   ├── image.hpp
│   ├── rgb_image.hpp
│   └── statistics.hpp
├── test/
│   └── test_statistics.cpp # Unit tests
├── data/
│   └── known_images/       # Sample database + BMP files
└── README.md
```

---

## Class Design

```
Image (base)
├── load()           — virtual, reads BMP
├── get_pixel()      — virtual
├── get_dimensions() — virtual
│
├── GrayscaleImage   — 1-channel, word-aligned rows
└── RGB_Image        — 3-channel, word-aligned rows
        │
Statistics
├── compute_mean()
├── compute_variance()
└── compute_hash()

generate_transform_variants(img)   — returns 8 Image variants
```

---

## Author

Madhav — C++ Systems Programming, Monash University
