#include "CsvEquivalencyReader.h"
#include "EquivalencySearchEngine.h"
#include "ResultExporter.h"
#include "TextUtil.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {
const std::vector<std::string> defaultFiles = {
    "SEATTLEU_EQUIVALENCY_LIST.csv", "UW_EQUIVALENCY_LIST.csv",
    "UWB_EQUIVALENCY_LIST.csv", "UWT_EQUIVALENCY_LIST.csv",
    "WSU_EQUIVALENCY_LIST.csv" // Optional: skip if missing.
};

// Find default data even when launched from build/ or build/Debug/.
fs::path resolveDefaultFile(const std::string& fileName, const fs::path& executable) {
    std::vector<fs::path> roots = {fs::current_path()};
    fs::path root = fs::absolute(executable).parent_path();
    for (int i = 0; i < 4; ++i) {
        if (!root.empty()) roots.push_back(root);
        if (root == root.parent_path()) break;
        root = root.parent_path();
    }
    for (const auto& base : roots) {
        auto candidate = base / "data" / fileName;
        if (fs::exists(candidate)) return candidate;
    }
    return fs::path("data") / fileName;
}

// Returns false on EOF so redirected input and Ctrl+D/Ctrl+Z exit cleanly.
bool prompt(const std::string& message, std::string& answer, bool required = false) {
    while (true) {
        std::cout << message << std::flush;
        if (!std::getline(std::cin, answer)) return false;
        answer = TextUtil::trim(answer);
        if (!required || !answer.empty()) return true;
        std::cout << "Input cannot be blank. Please try again.\n";
    }
}

void printMenu() {
    std::cout << "\n===== Course Equivalency Lookup =====\n"
              << "1. Search by school + course\n"
              << "2. Fuzzy search with one line\n"
              << "3. Show loaded schools\n"
              << "4. Export last search results to txt\n"
              << "5. Exit\n";
}

void printResults(const std::vector<SearchResult>& results, const EquivalencySearchEngine& engine) {
    if (results.empty()) {
        std::cout << "No matching results found. Try a shorter course code or a school abbreviation.\n";
        return;
    }
    std::cout << "\nFound " << results.size() << " result(s). Showing strongest matches first.\n"
              << std::string(125, '=') << '\n';
    for (size_t i = 0; i < results.size(); ++i) {
        std::cout << engine.getEquivalency(results[i].index).formatResult(i + 1);
        std::cout << "Score: " << results[i].score << '\n'
                  << std::string(125, '-') << '\n';
    }
}

bool askExport(const std::vector<SearchResult>& results, const EquivalencySearchEngine& engine) {
    if (results.empty()) {
        std::cout << "Nothing to export. Search for a course first.\n";
        return true;
    }
    while (true) {
        std::string answer;
        if (!prompt("Export these results to a txt file? (y/n): ", answer)) return false;
        answer = TextUtil::upper(answer);
        if (answer == "N" || answer == "NO") return true;
        if (answer == "Y" || answer == "YES") {
            std::string name;
            if (!prompt("Output file name, or press Enter for search_results.txt: ", name)) return false;
            try {
                const auto path = ResultExporter{}.exportToTextFile(name, results, engine);
                std::cout << "Results exported successfully: " << path.string() << '\n';
            } catch (const std::exception& error) {
                std::cout << "Could not export results: " << error.what() << '\n';
            }
            return true;
        }
        std::cout << "Please type y or n.\n";
    }
}
} // namespace

int main(int argc, char* argv[]) {
    try {
        CsvEquivalencyReader reader;
        EquivalencySearchEngine engine;
        std::vector<SearchResult> lastResults;
        std::vector<fs::path> files;
        if (argc > 1) {
            for (int i = 1; i < argc; ++i) files.emplace_back(argv[i]);
        } else {
            for (const auto& filename : defaultFiles)
                files.push_back(resolveDefaultFile(filename, argv[0]));
        }

        std::cout << "Loading CSV files...\n";
        for (const auto& file : files) {
            try {
                auto records = reader.readFile(file);
                const auto count = records.size();
                engine.addAll(std::move(records));
                std::cout << "Loaded " << count << " records from " << file.string() << '\n';
            } catch (const std::exception& error) {
                std::cout << "Skipped file: " << file.string() << '\n'
                          << "Reason: " << error.what() << '\n';
            }
        }
        std::cout << "Total searchable records: " << engine.size() << '\n';
        if (engine.size() == 0) {
            std::cout << "No course data was loaded. Please check the CSV files in the data folder.\n";
            return 1;
        }

        bool running = true;
        while (running) {
            printMenu();
            std::string choice;
            if (!prompt("Choose an option: ", choice, true)) break;
            try {
                if (choice == "1") {
                    std::string school, course;
                    do {
                        if (!prompt("School name or abbreviation, e.g. UW, BC, Bellevue, SeattleU: ", school)) {
                            running = false; break;
                        }
                        if (!prompt("Course code or words, e.g. CSE 142, CS210, programming: ", course)) {
                            running = false; break;
                        }
                        if (school.empty() && course.empty())
                            std::cout << "Please enter at least a school or a course. Both cannot be blank.\n";
                    } while (school.empty() && course.empty());
                    if (!running) break;
                    lastResults = engine.searchBySchoolAndCourse(school, course);
                    printResults(lastResults, engine);
                    if (!lastResults.empty() && !askExport(lastResults, engine)) running = false;
                } else if (choice == "2") {
                    std::string query;
                    if (!prompt("Type anything, e.g. 'uw cse142', 'bc cs210', 'seattleu programming': ", query, true)) break;
                    lastResults = engine.searchByKeyword(query);
                    printResults(lastResults, engine);
                    if (!lastResults.empty() && !askExport(lastResults, engine)) running = false;
                } else if (choice == "3") {
                    std::cout << "Loaded schools:\n";
                    for (const auto& school : engine.getSchools()) std::cout << "- " << school << '\n';
                } else if (choice == "4") {
                    if (!askExport(lastResults, engine)) running = false;
                } else if (choice == "5") {
                    running = false;
                } else {
                    std::cout << "Invalid option. Please enter 1, 2, 3, 4, or 5.\n";
                }
            } catch (const std::exception& error) {
                std::cout << "Something went wrong, but the program did not crash.\n"
                          << "Please try again. Reason: " << error.what() << '\n';
            }
        }
        std::cout << "Program ended.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << '\n';
        return 1;
    }
}
