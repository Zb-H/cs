#include "CourseEquivalency.h"
#include "TextUtil.h"

#include <sstream>
#include <utility>

namespace {
std::string shorten(const std::string& input, size_t width) {
    const std::string value = TextUtil::trim(input);
    if (value.size() <= width) return value;
    return width <= 3 ? value.substr(0, width) : value.substr(0, width - 3) + "...";
}

std::string center(const std::string& input, size_t width) {
    const std::string text = shorten(input, width);
    const size_t left = (width - text.size()) / 2;
    return std::string(left, ' ') + text + std::string(width - text.size() - left, ' ');
}
}

CourseEquivalency::CourseEquivalency(Course leftCourse, Course rightCourse,
                                     std::string comments, std::string beginDate,
                                     std::string endDate, std::string sourceFile)
    : leftCourse_(std::move(leftCourse)), rightCourse_(std::move(rightCourse)),
      comments_(TextUtil::collapseWhitespace(comments)),
      beginDate_(TextUtil::trim(beginDate)), endDate_(TextUtil::trim(endDate)),
      sourceFile_(TextUtil::trim(sourceFile)) {}

std::string CourseEquivalency::getSearchText() const {
    return leftCourse_.getSearchText() + " " + rightCourse_.getSearchText() + " " + comments_;
}

std::string CourseEquivalency::formatResult(size_t resultNumber) const {
    constexpr size_t width = 58;
    std::ostringstream out;
    out << "Result #" << resultNumber << '\n';
    out << center(leftCourse_.getSchool(), width) << " | " << center(rightCourse_.getSchool(), width) << '\n';
    out << center(leftCourse_.getCourseCode(), width) << " | " << center(rightCourse_.getCourseCode(), width) << '\n';
    out << center(leftCourse_.getTitle(), width) << " | " << center(rightCourse_.getTitle(), width) << '\n';
    out << center("Credit: " + leftCourse_.getCredit(), width) << " | "
        << center("Credit: " + rightCourse_.getCredit(), width) << '\n';
    if (!comments_.empty()) out << "Comment: " << comments_ << '\n';
    if (!beginDate_.empty() || !endDate_.empty())
        out << "Dates: " << (beginDate_.empty() ? "N/A" : beginDate_) << " - "
            << (endDate_.empty() ? "Present" : endDate_) << '\n';
    if (!sourceFile_.empty()) out << "Source: " << sourceFile_ << '\n';
    return out.str();
}
