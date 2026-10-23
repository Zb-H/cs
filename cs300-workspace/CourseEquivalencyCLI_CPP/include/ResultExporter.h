#pragma once

#include "EquivalencySearchEngine.h"
#include <filesystem>
#include <string>
#include <vector>

class ResultExporter {
public:
    std::filesystem::path exportToTextFile(const std::string& filename,
                                           const std::vector<SearchResult>& results,
                                           const EquivalencySearchEngine& engine) const;
};
