#include "CsvEquivalencyReader.h"
#include "TextUtil.h"

#include <fstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {
using Row = std::vector<std::string>;

bool nonEmpty(const Row& row) {
    for (const auto& field : row) {
        if (!TextUtil::trim(field).empty()) return true;
    }
    return false;
}

// CSV must be parsed character by character: a quoted cell may contain newlines.
std::vector<Row> parseCsv(std::istream& stream) {
    std::vector<Row> rows;
    Row row;
    std::string field;
    bool inQuotes = false;
    char c;
    while (stream.get(c)) {
        if (c == '"') {
            if (inQuotes && stream.peek() == '"') {
                stream.get(c);
                field += '"';
            } else {
                inQuotes = !inQuotes;
            }
        } else if (c == ',' && !inQuotes) {
            row.push_back(std::move(field));
            field.clear();
        } else if ((c == '\n' || c == '\r') && !inQuotes) {
            if (c == '\r' && stream.peek() == '\n') stream.get(c);
            row.push_back(std::move(field));
            field.clear();
            if (nonEmpty(row)) rows.push_back(std::move(row));
            row.clear();
        } else {
            field += c;
        }
    }
    if (inQuotes) throw std::runtime_error("Unclosed quoted CSV field");
    row.push_back(std::move(field));
    if (nonEmpty(row)) rows.push_back(std::move(row));
    return rows;
}

std::string cell(const Row& row, int index) {
    if (index < 0 || static_cast<size_t>(index) >= row.size()) return "";
    return TextUtil::trim(row[static_cast<size_t>(index)]);
}

std::vector<std::string> splitCourseCell(const std::string& value) {
    std::vector<std::string> courses;
    std::string line;
    for (size_t i = 0; i < value.size(); ++i) {
        const char c = value[i];
        if (c == '\r' || c == '\n') {
            if (!TextUtil::trim(line).empty()) courses.push_back(TextUtil::trim(line));
            line.clear();
            if (c == '\r' && i + 1 < value.size() && value[i + 1] == '\n') ++i;
        } else {
            line += c;
        }
    }
    if (!TextUtil::trim(line).empty()) courses.push_back(TextUtil::trim(line));
    return courses;
}

std::string adjustedSchool(const std::string& rawSchool, const std::string& sourceFile) {
    auto school = TextUtil::cleanSchoolName(rawSchool);
    auto fileName = TextUtil::normalizeCompact(sourceFile);
    if (school == "UNIVERSITY OF WASHINGTON" && fileName.find("UWB") != std::string::npos)
        return "UNIVERSITY OF WASHINGTON BOTHELL";
    if (school == "UNIVERSITY OF WASHINGTON" && fileName.find("UWT") != std::string::npos)
        return "UNIVERSITY OF WASHINGTON TACOMA";
    return school;
}
} // namespace

std::vector<CourseEquivalency> CsvEquivalencyReader::readFile(const std::filesystem::path& filePath) const {
    std::ifstream input(filePath, std::ios::binary);
    if (!input) throw std::runtime_error("File does not exist or cannot be opened: " + filePath.string());
    const auto rows = parseCsv(input);
    if (!input.eof() && input.fail()) throw std::runtime_error("Could not read CSV: " + filePath.string());
    if (rows.empty()) return {};

    std::unordered_map<std::string, int> headers;
    for (size_t i = 0; i < rows.front().size(); ++i) {
        std::string key = TextUtil::normalizeWords(rows.front()[i]);
        // UTF-8 BOM in the first CSV column is optional.
        if (i == 0 && rows.front()[i].compare(0, 3, "\xEF\xBB\xBF") == 0)
            key = TextUtil::normalizeWords(rows.front()[i].substr(3));
        headers[key] = static_cast<int>(i);
    }
    auto column = [&](const std::string& name, bool required) -> int {
        auto found = headers.find(name);
        if (found != headers.end()) return found->second;
        if (required) throw std::runtime_error("Missing required column: " + name);
        return -1;
    };

    const int transferSchool = column("TRANSFER INSTITUTION", true);
    const int transferCourse = column("TRANSFER COURSE", true);
    const int receiveSchool = column("RECEIVE INSTITUTION", true);
    const int equivalentCourse = column("EQUIVALENT COURSE", true);
    const int comments = column("COMMENTS", false);
    const int beginDate = column("BEGIN DATE", false);
    const int endDate = column("END DATE", false);

    std::vector<CourseEquivalency> equivalents;
    const std::string sourceName = filePath.filename().string();
    for (size_t i = 1; i < rows.size(); ++i) {
        const Row& row = rows[i];
        const auto leftSchool = adjustedSchool(cell(row, transferSchool), sourceName);
        const auto rightSchool = adjustedSchool(cell(row, receiveSchool), sourceName);
        const auto leftCell = cell(row, transferCourse);
        const auto rightCell = cell(row, equivalentCourse);
        if (leftSchool.empty() || rightSchool.empty() || leftCell.empty() || rightCell.empty()) continue;

        const auto leftCourses = splitCourseCell(leftCell);
        const auto rightCourses = splitCourseCell(rightCell);
        for (const auto& left : leftCourses) {
            for (const auto& right : rightCourses) {
                equivalents.emplace_back(Course(leftSchool, left), Course(rightSchool, right),
                                         cell(row, comments), cell(row, beginDate),
                                         cell(row, endDate), sourceName);
            }
        }
    }
    return equivalents;
}
