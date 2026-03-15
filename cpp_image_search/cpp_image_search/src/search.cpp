/**
 * search.cpp — Image transform matcher
 *
 * Usage: ./search <database.tsv> <unknown_images_dir/>
 *
 * For each unknown image, generates all 8 dihedral transform variants,
 * computes statistics for each, and matches against the known database.
 */

#include "image.hpp"
#include "rgb_image.hpp"
#include "statistics.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct DBEntry {
    std::string filename;
    double      mean;
    double      variance;
    uint32_t    hash;
};

// ── Transform label helpers ─────────────────────────────────────────────────
static const char* TRANSFORM_NAMES[8] = {
    "0°",        "90° CW",    "180°",      "270° CW",
    "Mirror",    "Mirror+90°","Mirror+180°","Mirror+270°"
};

// ── Load TSV database ────────────────────────────────────────────────────────
std::vector<DBEntry> load_database(const std::string& path)
{
    std::vector<DBEntry> db;
    std::ifstream f(path);
    if (!f) { std::cerr << "Cannot open database: " << path << "\n"; return db; }

    std::string line;
    std::getline(f, line); // skip header
    while (std::getline(f, line)) {
        std::istringstream ss(line);
        DBEntry e;
        std::string hash_str;
        if (ss >> e.filename >> e.mean >> e.variance >> hash_str) {
            e.hash = static_cast<uint32_t>(std::stoul(hash_str, nullptr, 16));
            db.push_back(e);
        }
    }
    return db;
}

// ── Load image (auto-detect grayscale vs RGB by filename suffix convention) ──
std::unique_ptr<Image> load_image(const std::string& path)
{
    // Heuristic: if filename contains "_rgb" treat as RGB, else grayscale
    if (path.find("_rgb") != std::string::npos) {
        auto img = std::make_unique<RGB_Image>();
        if (img->load(path)) return img;
    } else {
        // GrayscaleImage would be a separate class; stub here returns nullptr
        // In full build, swap for: auto img = std::make_unique<GrayscaleImage>();
    }
    return nullptr;
}

// ── Generate 8 dihedral transform variants (stub — full impl in image.cpp) ──
std::vector<std::pair<std::string, Statistics>>
generate_variants(const Image& img)
{
    std::vector<std::pair<std::string, Statistics>> variants;
    // In the full implementation this calls img.rotate_cw() / img.mirror_h()
    // and wraps each result in a Statistics object.
    // Stub: just returns base statistics for compilation.
    variants.emplace_back(TRANSFORM_NAMES[0], Statistics(img));
    return variants;
}

// ── Main ─────────────────────────────────────────────────────────────────────
int main(int argc, char* argv[])
{
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <database.tsv> <unknown_dir/>\n";
        return 1;
    }

    auto db      = load_database(argv[1]);
    auto unk_dir = fs::path(argv[2]);

    if (db.empty()) { std::cerr << "Database is empty or unreadable.\n"; return 1; }
    if (!fs::is_directory(unk_dir)) { std::cerr << "Not a directory: " << unk_dir << "\n"; return 1; }

    std::cout << "\n=== Image Transform Matcher ===\n\n";

    for (const auto& entry : fs::directory_iterator(unk_dir)) {
        if (entry.path().extension() != ".bmp") continue;

        auto img = load_image(entry.path().string());
        if (!img) { std::cerr << "Could not load: " << entry.path() << "\n"; continue; }

        auto variants = generate_variants(*img);
        bool matched  = false;

        for (const auto& [transform, stats] : variants) {
            for (const auto& db_entry : db) {
                if (stats.matches(Statistics::from_tsv_entry(db_entry.mean,
                                                              db_entry.variance,
                                                              db_entry.hash))) {
                    std::cout << entry.path().filename().string()
                              << "  →  " << db_entry.filename
                              << "  [transform: " << transform << "]\n";
                    matched = true;
                    break;
                }
            }
            if (matched) break;
        }

        if (!matched)
            std::cout << entry.path().filename().string() << "  →  NO MATCH\n";
    }

    return 0;
}
