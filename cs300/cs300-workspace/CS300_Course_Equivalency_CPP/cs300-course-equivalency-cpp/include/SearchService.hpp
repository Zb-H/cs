#pragma once

#include "CourseEquivalency.hpp"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

enum class SearchMode { TransferCourse, EquivalentCourse, Keyword };

// Keeps references to the repository's immutable vector. Build after CSV imports.
class SearchService {
public:
    explicit SearchService(const std::vector<CourseEquivalency>& records);
    std::size_t count() const { return records_.size(); }
    const CourseEquivalency& at(std::size_t id) const { return records_.at(id); }
    std::vector<std::size_t> findAll(const std::string& institution = "") const;
    std::vector<std::string> institutions() const;
    std::vector<std::size_t> search(const std::string& query, SearchMode mode,
                                    const std::string& institution = "") const;
    // Baseline linear implementation for correctness/performance comparisons.
    std::vector<std::size_t> linearExact(const std::string& code, SearchMode mode,
                                         const std::string& institution = "") const;
private:
    const std::vector<CourseEquivalency>& records_;
    std::unordered_map<std::string, std::vector<std::size_t>> transferIndex_;
    std::unordered_map<std::string, std::vector<std::size_t>> equivalentIndex_;
    bool matchesSchool(std::size_t id, const std::string& school) const;
    std::vector<std::size_t> sortResults(std::vector<std::size_t> ids) const;
};
