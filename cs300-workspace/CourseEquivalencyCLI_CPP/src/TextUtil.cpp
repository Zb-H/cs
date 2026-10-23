#include "TextUtil.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <vector>

namespace {
bool isSpace(unsigned char c) { return std::isspace(c) != 0; }
}

namespace TextUtil {
std::string trim(const std::string& text) {
    const auto first = std::find_if_not(text.begin(), text.end(),
                                        [](char c) { return isSpace(static_cast<unsigned char>(c)); });
    const auto last = std::find_if_not(text.rbegin(), text.rend(),
                                       [](char c) { return isSpace(static_cast<unsigned char>(c)); }).base();
    return first >= last ? "" : std::string(first, last);
}

std::string collapseWhitespace(const std::string& text) {
    std::string result;
    bool pendingSpace = false;
    for (unsigned char c : text) {
        if (isSpace(c)) {
            pendingSpace = !result.empty();
        } else {
            if (pendingSpace) result += ' ';
            result += static_cast<char>(c);
            pendingSpace = false;
        }
    }
    return result;
}

std::string upper(const std::string& text) {
    std::string result = text;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return result;
}

std::string normalizeWords(const std::string& text) {
    const std::string value = upper(text);
    std::string result;
    bool pendingSpace = false;
    for (unsigned char c : value) {
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            if (pendingSpace && !result.empty()) result += ' ';
            result += static_cast<char>(c);
            pendingSpace = false;
        } else {
            pendingSpace = true;
        }
    }
    return result;
}

std::string normalizeCompact(const std::string& text) {
    const std::string value = upper(text);
    std::string result;
    for (unsigned char c : value) {
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            result += static_cast<char>(c);
        }
    }
    return result;
}

std::string cleanSchoolName(const std::string& rawSchool) {
    std::string school = collapseWhitespace(upper(trim(rawSchool)));
    const std::vector<std::string> removable = {
        " COURSE DESCRIPTIONS", " COURSE DESCRIPTION", " EQUIVALENCY LIST",
        " EQUIVALENCY", " TRANSFER GUIDE", " TRANSFER COURSE GUIDE", " COURSES"
    };
    for (const auto& phrase : removable) {
        const auto position = school.find(phrase);
        if (position != std::string::npos) school = trim(school.substr(0, position));
    }
    if (school.find("BELLEVUE COLLEGE") != std::string::npos ||
        school.find("BELLEVUE COMMUNITY COLLEGE") != std::string::npos) return "BELLEVUE COLLEGE";
    if (school.find("UNIVERSITY OF WASHINGTON BOTHELL") != std::string::npos)
        return "UNIVERSITY OF WASHINGTON BOTHELL";
    if (school.find("UNIVERSITY OF WASHINGTON TACOMA") != std::string::npos)
        return "UNIVERSITY OF WASHINGTON TACOMA";
    if (school.find("SEATTLE UNIVERSITY") != std::string::npos) return "SEATTLE UNIVERSITY";
    if (school.find("WASHINGTON STATE UNIVERSITY") != std::string::npos)
        return "WASHINGTON STATE UNIVERSITY";
    if (school.find("UNIVERSITY OF WASHINGTON") != std::string::npos)
        return "UNIVERSITY OF WASHINGTON";
    return school;
}

std::string expandSchoolAlias(const std::string& input) {
    const auto compact = normalizeCompact(input);
    const auto words = normalizeWords(input);
    if (compact == "BC" || words.find("BELLEVUE") != std::string::npos) return "BELLEVUE COLLEGE";
    if (compact == "UW" || compact == "UDUB" || words == "WASHINGTON")
        return "UNIVERSITY OF WASHINGTON";
    if (compact == "UWB" || words.find("BOTHELL") != std::string::npos)
        return "UNIVERSITY OF WASHINGTON BOTHELL";
    if (compact == "UWT" || words.find("TACOMA") != std::string::npos)
        return "UNIVERSITY OF WASHINGTON TACOMA";
    if (compact == "SU" || compact == "SEATTLEU" ||
        words.find("SEATTLE UNIVERSITY") != std::string::npos) return "SEATTLE UNIVERSITY";
    if (compact == "WSU" || words.find("WASHINGTON STATE") != std::string::npos)
        return "WASHINGTON STATE UNIVERSITY";
    return trim(input);
}

bool containsAllWords(const std::string& target, const std::string& query) {
    const auto normalizedTarget = normalizeWords(target);
    const auto normalizedQuery = normalizeWords(query);
    std::istringstream stream(normalizedQuery);
    std::string word;
    while (stream >> word) {
        if (normalizedTarget.find(word) == std::string::npos) return false;
    }
    return true;
}
} // namespace TextUtil
