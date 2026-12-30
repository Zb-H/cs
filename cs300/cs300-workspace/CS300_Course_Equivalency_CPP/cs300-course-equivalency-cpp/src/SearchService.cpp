#include "SearchService.hpp"

#include <algorithm>
#include <regex>
#include <set>
#include <unordered_set>

namespace {
std::vector<std::string> codesIn(const std::string& field) {
    // Detect all codes in rows where multiple source or equivalent classes occur.
    static const std::regex code(R"(\b((?:[A-Za-z&]{1,8}\s*){1,3})(\d{2,4}[A-Za-z]?)\b)");
    std::set<std::string> keys;
    for (std::sregex_iterator it(field.begin(), field.end(), code), end; it != end; ++it) {
        std::string key = compactSearchText((*it)[1].str() + (*it)[2].str());
        if (!key.empty()) keys.insert(std::move(key));
    }
    return {keys.begin(), keys.end()};
}

bool containsFlexible(const std::string& field, const std::string& query) {
    const auto normalized = normalizeSearchText(field);
    return normalized.find(query) != std::string::npos ||
           compactSearchText(field).find(compactSearchText(query)) != std::string::npos;
}
} // namespace

SearchService::SearchService(const std::vector<CourseEquivalency>& records) : records_(records) {
    for (std::size_t i = 0; i < records.size(); ++i) {
        for (const auto& key : codesIn(records[i].transferCourse)) transferIndex_[key].push_back(i);
        for (const auto& key : codesIn(records[i].equivalentCourse)) equivalentIndex_[key].push_back(i);
    }
}

bool SearchService::matchesSchool(std::size_t id, const std::string& school) const {
    if (school.empty()) return true;
    const auto key = institutionName(school);
    const auto& record = records_[id];
    return institutionName(record.transferInstitution) == key ||
           institutionName(record.receiveInstitution) == key;
}

std::vector<std::size_t> SearchService::sortResults(std::vector<std::size_t> ids) const {
    std::sort(ids.begin(), ids.end(), [&](std::size_t a, std::size_t b) {
        const auto& lhs = records_[a];
        const auto& rhs = records_[b];
        return std::tie(lhs.transferCourse, lhs.equivalentCourse, lhs.transferInstitution, a) <
               std::tie(rhs.transferCourse, rhs.equivalentCourse, rhs.transferInstitution, b);
    });
    return ids;
}

std::vector<std::size_t> SearchService::findAll(const std::string& institution) const {
    std::vector<std::size_t> ids;
    for (std::size_t i = 0; i < records_.size(); ++i)
        if (matchesSchool(i, institution)) ids.push_back(i);
    return sortResults(std::move(ids));
}

std::vector<std::string> SearchService::institutions() const {
    std::set<std::string> names;
    for (const auto& r : records_) {
        names.insert(institutionName(r.transferInstitution));
        names.insert(institutionName(r.receiveInstitution));
    }
    return {names.begin(), names.end()};
}

std::vector<std::size_t> SearchService::search(const std::string& query, SearchMode mode,
                                                const std::string& institution) const {
    const auto normalized = normalizeSearchText(query);
    if (normalized.empty()) return findAll(institution);

    const auto key = courseCodeKey(query, true);
    if (!key.empty() && mode != SearchMode::Keyword) {
        const auto& index = mode == SearchMode::TransferCourse ? transferIndex_ : equivalentIndex_;
        const auto it = index.find(key);
        if (it == index.end()) return {};
        std::vector<std::size_t> ids;
        for (std::size_t id : it->second) if (matchesSchool(id, institution)) ids.push_back(id);
        return sortResults(std::move(ids));
    }
    std::vector<std::size_t> result;
    for (std::size_t i = 0; i < records_.size(); ++i) {
        if (!matchesSchool(i, institution)) continue;
        const auto& r = records_[i];
        bool matched = false;
        switch (mode) {
            case SearchMode::TransferCourse: matched = containsFlexible(r.transferCourse, normalized); break;
            case SearchMode::EquivalentCourse: matched = containsFlexible(r.equivalentCourse, normalized); break;
            case SearchMode::Keyword:
                matched = containsFlexible(r.transferCourse, normalized) ||
                          containsFlexible(r.equivalentCourse, normalized) ||
                          containsFlexible(r.comments, normalized) ||
                          containsFlexible(r.transferInstitution, normalized) ||
                          containsFlexible(r.receiveInstitution, normalized);
                break;
        }
        if (matched) result.push_back(i);
    }
    return sortResults(std::move(result));
}

std::vector<std::size_t> SearchService::linearExact(const std::string& code, SearchMode mode,
                                                     const std::string& institution) const {
    const auto key = courseCodeKey(code, true);
    if (key.empty() || mode == SearchMode::Keyword) return {};
    std::vector<std::size_t> ids;
    for (std::size_t i = 0; i < records_.size(); ++i) {
        if (!matchesSchool(i, institution)) continue;
        const auto& field = mode == SearchMode::TransferCourse ?
                            records_[i].transferCourse : records_[i].equivalentCourse;
        for (const auto& fieldKey : codesIn(field)) {
            if (fieldKey == key) { ids.push_back(i); break; }
        }
    }
    return sortResults(std::move(ids));
}
