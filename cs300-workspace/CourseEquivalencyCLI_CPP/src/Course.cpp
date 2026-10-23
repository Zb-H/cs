#include "Course.h"
#include "TextUtil.h"

#include <cctype>
#include <regex>
#include <sstream>

namespace {
const std::regex creditPattern(R"(\((\d+(?:\.\d+)?(?:-\d+(?:\.\d+)?)?)\)\s*$)");
}

Course::Course(std::string school, std::string rawCourseText)
    : school_(TextUtil::cleanSchoolName(school)),
      rawCourseText_(TextUtil::collapseWhitespace(rawCourseText)),
      credit_("N/A") {
    std::smatch match;
    std::string withoutCredit = rawCourseText_;
    if (std::regex_search(withoutCredit, match, creditPattern)) {
        credit_ = match[1].str();
        withoutCredit = TextUtil::trim(withoutCredit.substr(0, static_cast<size_t>(match.position())));
    }

    std::istringstream tokens(withoutCredit);
    std::string token;
    while (tokens >> token) {
        if (!courseCode_.empty()) courseCode_ += ' ';
        courseCode_ += token;
        bool hasDigit = false;
        for (unsigned char c : token) {
            if (std::isdigit(c)) { hasDigit = true; break; }
        }
        if (hasDigit) break;
    }
    if (courseCode_.empty()) {
        courseCode_ = "UNKNOWN";
    } else {
        // A title follows the first token containing a digit.
        title_ = TextUtil::trim(withoutCredit.substr(courseCode_.size()));
        // For a course with no digits, Java uses the first token as the code.
        if (title_.empty() && withoutCredit.find_first_of("0123456789") == std::string::npos) {
            std::istringstream first(withoutCredit);
            first >> courseCode_;
            title_ = TextUtil::trim(withoutCredit.substr(courseCode_.size()));
        }
    }
}

std::string Course::getSearchText() const {
    return school_ + " " + courseCode_ + " " + title_ + " " + rawCourseText_;
}

std::string Course::toString() const {
    std::string display = school_ + " - " + courseCode_;
    if (!title_.empty()) display += " " + title_;
    return display + " | Credit: " + credit_;
}
