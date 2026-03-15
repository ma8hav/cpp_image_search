#pragma once

#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief Abstract base class representing a 2D image.
 *
 * Row data is stored in 4-byte word-aligned format (little-endian),
 * consistent with standard BMP row padding.
 */
class Image {
public:
    virtual ~Image() = default;

    virtual bool load(const std::string& filepath) = 0;

    /** @brief Return pixel value at (row, col). For RGB, returns luminance. */
    virtual uint8_t get_pixel(int row, int col) const = 0;

    virtual int width()    const = 0;
    virtual int height()   const = 0;
    virtual int channels() const = 0;

    std::string filename() const { return filename_; }

    /** @brief Generate a 90°-clockwise rotated copy. */
    virtual std::vector<uint8_t> rotate_cw() const;

    /** @brief Generate a horizontally mirrored copy. */
    virtual std::vector<uint8_t> mirror_h() const;

protected:
    std::string          filename_;
    std::vector<uint8_t> data_;    // flat pixel buffer
    int                  width_   = 0;
    int                  height_  = 0;

    /** @brief Compute BMP row stride with 4-byte word alignment. */
    static int row_stride(int width, int channels) {
        int raw = width * channels;
        return (raw + 3) & ~3;   // round up to nearest multiple of 4
    }
};
