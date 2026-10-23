#pragma once

#include "Course.h"
#include <string>

class CourseEquivalency {
public:
    CourseEquivalency(Course leftCourse, Course rightCourse,
                      std::string comments, std::string beginDate,
                      std::string endDate, std::string sourceFile);

    const Course& getLeftCourse() const { return leftCourse_; }
    const Course& getRightCourse() const { return rightCourse_; }
    const std::string& getComments() const { return comments_; }
    const std::string& getBeginDate() const { return beginDate_; }
    const std::string& getEndDate() const { return endDate_; }
    const std::string& getSourceFile() const { return sourceFile_; }
    std::string getSearchText() const;
    std::string formatResult(size_t resultNumber) const;

private:
    Course leftCourse_;
    Course rightCourse_;
    std::string comments_;
    std::string beginDate_;
    std::string endDate_;
    std::string sourceFile_;
};
