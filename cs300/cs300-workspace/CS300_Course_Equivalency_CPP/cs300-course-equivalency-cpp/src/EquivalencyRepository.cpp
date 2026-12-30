#include "EquivalencyRepository.hpp"
#include "Csv.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <unordered_map>

void EquivalencyRepository::loadFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error("Cannot open CSV file: " + path);
    try { loadStream(file); }
    catch (const std::exception& e) { throw std::runtime_error(path + ": " + e.what()); }
}

void EquivalencyRepository::loadStream(std::istream& input) {
    const auto rows = readCsv(input);
    if (rows.empty()) throw std::runtime_error("CSV file has no header");
    std::unordered_map<std::string, std::size_t> columns;
    for (std::size_t i = 0; i < rows.front().size(); ++i) {
        std::string key;
        for (unsigned char ch : rows.front()[i]) if (std::isalnum(ch)) key.push_back(static_cast<char>(std::tolower(ch)));
        columns[key] = i;
    }
    const std::vector<std::string> required = {
        "transferinstitution", "transfercourse", "receiveinstitution", "equivalentcourse",
        "comments", "begindate", "enddate"
    };
    for (const auto& key : required)
        if (!columns.count(key)) throw std::runtime_error("Missing CSV header: " + key);

    // Validate the complete file before appending anything (no partial imports).
    std::vector<CourseEquivalency> loaded;
    loaded.reserve(rows.size() - 1);
    for (std::size_t i = 1; i < rows.size(); ++i) {
        const auto& row = rows[i];
        if (row.size() != rows.front().size())
            throw std::runtime_error("CSV row " + std::to_string(i + 1) + " has the wrong number of columns");
        auto get = [&](const std::string& key) -> std::string { return row.at(columns.at(key)); };
        CourseEquivalency record{get("transferinstitution"), get("transfercourse"),
                                 get("receiveinstitution"), get("equivalentcourse"),
                                 get("comments"), get("begindate"), get("enddate")};
        if (record.transferInstitution.empty() || record.receiveInstitution.empty() ||
            record.transferCourse.empty() || record.equivalentCourse.empty())
            throw std::runtime_error("CSV row " + std::to_string(i + 1) + " is missing a required course/institution");
        loaded.push_back(std::move(record));
    }
    records_.insert(records_.end(), loaded.begin(), loaded.end());
}
