#pragma once

#include <string>

// A directional mapping exactly as represented by one source CSV record.
struct CourseEquivalency {
    std::string transferInstitution;
    std::string transferCourse;
    std::string receiveInstitution;
    std::string equivalentCourse;
    std::string comments;
    std::string beginDate;
    std::string endDate;

    std::string transferSubject() const;
    std::string equivalentSubject() const;
    int equivalentCredits() const; // First parenthesized integer, or -1 if absent (matches original Java).
};

// Institution names in BC exports sometimes include page labels (not new schools).
// The raw CSV fields above are preserved for display/export.
std::string institutionName(const std::string& rawName);
std::string normalizeSearchText(const std::string& text);
std::string compactSearchText(const std::string& text);
std::string courseCodeKey(const std::string& text, bool requireWholeText = false);
