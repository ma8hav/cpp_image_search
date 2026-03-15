#pragma once

#include "image.hpp"
#include <array>

/**
 * @brief RGB (3-channel) image subclass.
 *
 * Inherits from Image. Pixel access returns luminance (greyscale equivalent)
 * for compatibility with Statistics; raw RGB triplet available via get_rgb().
 */
class RGB_Image : public Image {
public:
    bool load(const std::string& filepath) override;

    /** @brief Returns greyscale luminance: 0.299R + 0.587G + 0.114B */
    uint8_t get_pixel(int row, int col) const override;

    /** @brief Returns raw {R, G, B} triplet at (row, col). */
    std::array<uint8_t, 3> get_rgb(int row, int col) const;

    int width()    const override { return width_;  }
    int height()   const override { return height_; }
    int channels() const override { return 3; }

private:
    // pixel data stored as interleaved BGR (BMP convention)
    // index = row * row_stride(width_, 3) + col * 3
};
