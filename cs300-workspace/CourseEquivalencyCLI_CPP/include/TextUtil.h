#pragma once

#include <string>

namespace TextUtil {
std::string trim(const std::string& text);
std::string collapseWhitespace(const std::string& text);
std::string upper(const std::string& text);
std::string normalizeWords(const std::string& text);
std::string normalizeCompact(const std::string& text);
std::string cleanSchoolName(const std::string& rawSchool);
std::string expandSchoolAlias(const std::string& input);
bool containsAllWords(const std::string& target, const std::string& query);
}
