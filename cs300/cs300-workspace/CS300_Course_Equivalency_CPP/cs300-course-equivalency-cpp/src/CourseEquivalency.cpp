#include "CourseEquivalency.hpp"

#include <algorithm>
#include <cctype>
#include <regex>
#include <sstream>

namespace {
std::string trim(const std::string& s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}
std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return s;
}
std::string subject(const std::string& s) {
    auto p = s.find_first_of(" \t\r\n");
    return s.substr(0, p);
}
} // namespace

std::string CourseEquivalency::transferSubject() const { return subject(transferCourse); }
std::string CourseEquivalency::equivalentSubject() const { return subject(equivalentCourse); }

int CourseEquivalency::equivalentCredits() const {
    static const std::regex credits(R"(\((\d+)\))");
    std::smatch match;
    if (std::regex_search(equivalentCourse, match, credits)) {
        try { return std::stoi(match[1].str()); } catch (...) { return -1; }
    }
    return -1;
}

std::string institutionName(const std::string& rawName) {
    std::string name = upper(trim(rawName));
    for (const auto suffix : {" COURSE DESCRIPTIONS", " UNDERGRADUATE STUDY"}) {
        const std::string s = suffix;
        if (name.size() > s.size() && name.compare(name.size() - s.size(), s.size(), s) == 0) {
            name.resize(name.size() - s.size());
            break;
        }
    }
    if (name == "BELLEVUE COMMUNITY COLLEGE") name = "BELLEVUE COLLEGE";
    return name;
}

std::string normalizeSearchText(const std::string& text) {
    std::string result;
    bool space = false;
    for (unsigned char ch : text) {
        if (ch == '&') continue; // MATH& 151 should match MATH 151
        if (std::isalnum(ch)) {
            if (space && !result.empty()) result.push_back(' ');
            result.push_back(static_cast<char>(std::tolower(ch)));
            space = false;
        } else {
            space = true;
        }
    }
    return result;
}

std::string compactSearchText(const std::string& text) {
    std::string result;
    for (char ch : normalizeSearchText(text)) if (ch != ' ') result.push_back(ch);
    return result;
}

std::string courseCodeKey(const std::string& text, bool requireWholeText) {
    // Accept course descriptions (CSE 142 COMPUTER PROGRAMMING ...) or exact
    // user queries (CSE142, MATH& 151, A A 210); reject keyword-only queries.
    static const std::regex code(R"(^\s*([A-Za-z][A-Za-z& ]*)\s*(\d+[A-Za-z]?)\b)");
    std::smatch match;
    if (!std::regex_search(text, match, code)) return {};
    if (requireWholeText && !trim(text.substr(match.length())).empty()) return {};
    return compactSearchText(match[1].str() + match[2].str());
}
