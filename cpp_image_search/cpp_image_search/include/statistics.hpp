#pragma once

#include "image.hpp"
#include <cstdint>
#include <string>

/**
 * @brief Computes statistical fingerprints for an Image.
 *
 * Works for both GrayscaleImage and RGB_Image (via get_pixel() luminance).
 */
class Statistics {
public:
    explicit Statistics(const Image& img);

    double   mean()     const { return mean_;     }
    double   variance() const { return variance_;  }
    uint32_t hash()     const { return hash_;      }

    /** @brief Return a tab-separated string: mean\tvariance\thash */
    std::string to_tsv() const;

    /** @brief Check if this fingerprint matches another within tolerances. */
    bool matches(const Statistics& other,
                 double mean_tol = 0.5,
                 double var_tol  = 2.0) const;

private:
    double   mean_;
    double   variance_;
    uint32_t hash_;

    void compute(const Image& img);

    /** @brief Lightweight perceptual hash: sum of pixel values XOR'd with indices. */
    static uint32_t compute_hash(const Image& img);
};
