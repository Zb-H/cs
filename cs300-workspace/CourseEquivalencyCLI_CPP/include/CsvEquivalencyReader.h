#pragma once

#include "CourseEquivalency.h"
#include <filesystem>
#include <vector>

class CsvEquivalencyReader {
public:
    // Supports quoted commas, escaped quotes, multi-line fields and optional columns.
    // Throws std::runtime_error for missing files or invalid headers.
    std::vector<CourseEquivalency> readFile(const std::filesystem::path& filePath) const;
};
