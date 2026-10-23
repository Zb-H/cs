#pragma once

#include "SearchResult.h"
#include <string>
#include <vector>

class EquivalencySearchEngine {
public:
    void addAll(std::vector<CourseEquivalency> records);
    size_t size() const { return equivalencies_.size(); }
    const CourseEquivalency& getEquivalency(size_t index) const { return equivalencies_.at(index); }
    std::vector<SearchResult> searchBySchoolAndCourse(const std::string& school,
                                                       const std::string& course) const;
    std::vector<SearchResult> searchByKeyword(const std::string& query) const;
    std::vector<std::string> getSchools() const;

private:
    int scoreSide(const Course& course, const std::string& school, const std::string& code) const;
    int scoreSchool(const std::string& school, const std::string& query) const;
    int scoreCourse(const Course& course, const std::string& query) const;
    int scoreKeyword(const CourseEquivalency& equivalency, const std::string& raw,
                     const std::string& expanded) const;
    int scoreSmartCombinedQuery(const Course& course, const std::string& query) const;
    static void sortAndLimit(std::vector<SearchResult>& results);
    std::vector<CourseEquivalency> equivalencies_;
};
