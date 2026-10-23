#pragma once

#include <string>

class Course {
public:
    Course(std::string school, std::string rawCourseText);

    const std::string& getSchool() const { return school_; }
    const std::string& getRawCourseText() const { return rawCourseText_; }
    const std::string& getCourseCode() const { return courseCode_; }
    const std::string& getTitle() const { return title_; }
    const std::string& getCredit() const { return credit_; }
    std::string getSearchText() const;
    std::string toString() const;

private:
    std::string school_;
    std::string rawCourseText_;
    std::string courseCode_;
    std::string title_;
    std::string credit_;
};
