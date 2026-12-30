#pragma once

#include "CourseEquivalency.hpp"
#include <istream>
#include <string>
#include <vector>

class EquivalencyRepository {
public:
    void loadFile(const std::string& path); // Appends; accepts multiple CSV datasets.
    void loadStream(std::istream& input);
    const std::vector<CourseEquivalency>& findAll() const { return records_; }
private:
    std::vector<CourseEquivalency> records_;
};
