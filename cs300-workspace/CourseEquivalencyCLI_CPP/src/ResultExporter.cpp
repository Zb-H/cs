#include "ResultExporter.h"
#include "TextUtil.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <stdexcept>

std::filesystem::path ResultExporter::exportToTextFile(const std::string& filename,
    const std::vector<SearchResult>& results, const EquivalencySearchEngine& engine) const {
    std::string safeName = TextUtil::trim(filename);
    if (safeName.empty()) safeName = "search_results.txt";
    for (char& c : safeName) {
        if (std::string("\\/:*?\"<>|").find(c) != std::string::npos) c = '_';
    }
    std::string lowercase = safeName;
    std::transform(lowercase.begin(), lowercase.end(), lowercase.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    if (lowercase.size() < 4 || lowercase.substr(lowercase.size() - 4) != ".txt") safeName += ".txt";
    std::ofstream out(safeName);
    if (!out) throw std::runtime_error("Could not open output file: " + safeName);

    std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    out << "Course Equivalency Search Results\n";
    if (local) out << "Generated: " << std::put_time(local, "%Y-%m-%d %H:%M:%S") << '\n';
    out << "Total results: " << results.size() << '\n' << std::string(125, '=') << '\n';
    for (size_t i = 0; i < results.size(); ++i) {
        out << engine.getEquivalency(results[i].index).formatResult(i + 1);
        out << "Score: " << results[i].score << '\n' << std::string(125, '-') << '\n';
    }
    if (!out) throw std::runtime_error("Write failed: " + safeName);
    return safeName;
}
