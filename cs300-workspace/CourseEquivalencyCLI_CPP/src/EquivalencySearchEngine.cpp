#include "EquivalencySearchEngine.h"
#include "TextUtil.h"

#include <algorithm>
#include <set>
#include <utility>

namespace {
bool contains(const std::string& text, const std::string& term) {
    return text.find(term) != std::string::npos;
}

void removeAll(std::string& value, const std::string& term) {
    if (term.empty()) return;
    size_t position = 0;
    while ((position = value.find(term, position)) != std::string::npos) value.erase(position, term.size());
}
} // namespace

void EquivalencySearchEngine::addAll(std::vector<CourseEquivalency> records) {
    for (auto& record : records) equivalencies_.push_back(std::move(record));
}

std::vector<SearchResult> EquivalencySearchEngine::searchBySchoolAndCourse(
    const std::string& school, const std::string& code) const {
    std::vector<SearchResult> results;
    const auto schoolQuery = TextUtil::expandSchoolAlias(school);
    const auto courseQuery = TextUtil::trim(code);
    const bool hasSchool = !schoolQuery.empty();
    const bool hasCourse = !courseQuery.empty();
    if (!hasSchool && !hasCourse) return results;
    const int needed = hasSchool && hasCourse ? 85 : hasCourse ? 45 : 50;
    for (size_t i = 0; i < equivalencies_.size(); ++i) {
        const auto& eq = equivalencies_[i];
        const int score = std::max(scoreSide(eq.getLeftCourse(), schoolQuery, courseQuery),
                                   scoreSide(eq.getRightCourse(), schoolQuery, courseQuery));
        if (score >= needed) results.push_back({i, score});
    }
    sortAndLimit(results);
    return results;
}

std::vector<SearchResult> EquivalencySearchEngine::searchByKeyword(const std::string& query) const {
    std::vector<SearchResult> results;
    const auto raw = TextUtil::trim(query);
    if (raw.empty()) return results;
    const auto expanded = TextUtil::expandSchoolAlias(raw);
    for (size_t i = 0; i < equivalencies_.size(); ++i) {
        const int score = scoreKeyword(equivalencies_[i], raw, expanded);
        if (score >= 25) results.push_back({i, score});
    }
    sortAndLimit(results);
    return results;
}

int EquivalencySearchEngine::scoreSide(const Course& course, const std::string& school,
                                       const std::string& code) const {
    const bool hasSchool = !TextUtil::trim(school).empty();
    const bool hasCode = !TextUtil::trim(code).empty();
    const int schoolScore = hasSchool ? scoreSchool(course.getSchool(), school) : 0;
    const int courseScore = hasCode ? scoreCourse(course, code) : 0;
    if (hasSchool && hasCode) return schoolScore > 0 && courseScore > 0 ? schoolScore + courseScore : 0;
    return hasSchool ? schoolScore : courseScore;
}

int EquivalencySearchEngine::scoreSchool(const std::string& school, const std::string& query) const {
    const auto expanded = TextUtil::expandSchoolAlias(query);
    const auto schoolWords = TextUtil::normalizeWords(school);
    const auto queryWords = TextUtil::normalizeWords(expanded);
    const auto schoolCompact = TextUtil::normalizeCompact(school);
    const auto queryCompact = TextUtil::normalizeCompact(expanded);
    if (queryWords.empty()) return 0;
    if (schoolWords == queryWords || schoolCompact == queryCompact) return 60;
    if (contains(schoolWords, queryWords) || contains(queryWords, schoolWords)) return 50;
    if (TextUtil::containsAllWords(schoolWords, queryWords)) return 40;
    return 0;
}

int EquivalencySearchEngine::scoreCourse(const Course& course, const std::string& query) const {
    const auto storedCode = TextUtil::normalizeCompact(course.getCourseCode());
    const auto queryCode = TextUtil::normalizeCompact(query);
    const auto fullText = course.getSearchText();
    if (queryCode.empty()) return 0;
    if (storedCode == queryCode) return 80;
    if (contains(storedCode, queryCode) || contains(queryCode, storedCode)) return 65;
    if (TextUtil::containsAllWords(fullText, query)) return 45;
    if (contains(TextUtil::normalizeWords(fullText), TextUtil::normalizeWords(query))) return 35;
    return 0;
}

int EquivalencySearchEngine::scoreKeyword(const CourseEquivalency& eq, const std::string& raw,
                                          const std::string& expanded) const {
    const auto text = eq.getSearchText();
    const auto compactText = TextUtil::normalizeCompact(text);
    const auto compactRaw = TextUtil::normalizeCompact(raw);
    const auto compactExpanded = TextUtil::normalizeCompact(expanded);
    int score = 0;
    if (contains(compactText, compactRaw)) score += 45;
    if (compactRaw != compactExpanded && contains(compactText, compactExpanded)) score += 45;
    if (TextUtil::containsAllWords(text, raw)) score += 35;
    if (expanded != raw && TextUtil::containsAllWords(text, expanded)) score += 35;
    score = std::max(score, scoreCourse(eq.getLeftCourse(), raw));
    score = std::max(score, scoreCourse(eq.getRightCourse(), raw));
    score = std::max(score, scoreSchool(eq.getLeftCourse().getSchool(), raw));
    score = std::max(score, scoreSchool(eq.getRightCourse().getSchool(), raw));
    score = std::max(score, scoreSmartCombinedQuery(eq.getLeftCourse(), raw));
    score = std::max(score, scoreSmartCombinedQuery(eq.getRightCourse(), raw));
    return score;
}

int EquivalencySearchEngine::scoreSmartCombinedQuery(const Course& course, const std::string& query) const {
    // Keep the longer names first so branch aliases are not confused with UW.
    static const std::vector<std::string> aliases = {
        "BELLEVUE COLLEGE", "BELLEVUE", "BC",
        "UNIVERSITY OF WASHINGTON BOTHELL", "BOTHELL", "UWB",
        "UNIVERSITY OF WASHINGTON TACOMA", "TACOMA", "UWT",
        "UNIVERSITY OF WASHINGTON", "WASHINGTON", "UW", "UDUB",
        "SEATTLE UNIVERSITY", "SEATTLEU", "SU",
        "WASHINGTON STATE UNIVERSITY", "WASHINGTON STATE", "WSU"
    };
    const auto compact = TextUtil::normalizeCompact(query);
    const auto words = TextUtil::normalizeWords(query);
    for (const auto& alias : aliases) {
        const auto compactAlias = TextUtil::normalizeCompact(alias);
        const auto wordAlias = TextUtil::normalizeWords(alias);
        if (!contains(compact, compactAlias) && !contains(words, wordAlias)) continue;
        const int schoolScore = scoreSchool(course.getSchool(), alias);
        if (schoolScore == 0) continue;
        std::string restCompact = compact;
        std::string restWords = words;
        removeAll(restCompact, compactAlias);
        removeAll(restWords, wordAlias);
        const int courseScore = std::max(scoreCourse(course, restCompact),
                                         scoreCourse(course, TextUtil::trim(restWords)));
        if (courseScore > 0) return schoolScore + courseScore + 20;
    }
    return 0;
}

void EquivalencySearchEngine::sortAndLimit(std::vector<SearchResult>& results) {
    std::stable_sort(results.begin(), results.end(),
                     [](const SearchResult& a, const SearchResult& b) { return a.score > b.score; });
    if (results.size() > 50) results.resize(50);
}

std::vector<std::string> EquivalencySearchEngine::getSchools() const {
    std::set<std::string> schools;
    for (const auto& eq : equivalencies_) {
        schools.insert(eq.getLeftCourse().getSchool());
        schools.insert(eq.getRightCourse().getSchool());
    }
    return {schools.begin(), schools.end()};
}
