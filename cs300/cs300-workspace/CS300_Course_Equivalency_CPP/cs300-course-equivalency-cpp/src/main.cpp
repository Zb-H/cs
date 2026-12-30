#include "EquivalencyRepository.hpp"
#include "Export.hpp"
#include "SearchService.hpp"
#include "TransferPlan.hpp"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef COURSE_EQ_DEFAULT_CSV
#define COURSE_EQ_DEFAULT_CSV "data/course_equivalencies.csv"
#endif

namespace {
std::string ask(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string response;
    if (!std::getline(std::cin, response)) throw std::runtime_error("Input closed");
    return response;
}

void printRecord(const CourseEquivalency& r, std::size_t number) {
    std::cout << "\n" << number << ") " << institutionName(r.transferInstitution)
              << " | " << r.transferCourse << "\n"
              << "   -> " << institutionName(r.receiveInstitution) << " | " << r.equivalentCourse << "\n";
    if (!r.comments.empty()) std::cout << "   Notes: " << r.comments << "\n";
    if (!r.beginDate.empty() || !r.endDate.empty())
        std::cout << "   Dates: " << (r.beginDate.empty() ? "N/A" : r.beginDate)
                  << " to " << (r.endDate.empty() ? "N/A" : r.endDate) << "\n";
}

void printResults(const SearchService& service, const std::vector<std::size_t>& ids,
                  std::size_t maxResults = 20) {
    std::cout << "Found " << ids.size() << " record(s)";
    if (ids.size() > maxResults) std::cout << "; showing first " << maxResults;
    std::cout << ".\n";
    for (std::size_t i = 0; i < std::min(ids.size(), maxResults); ++i)
        printRecord(service.at(ids[i]), i + 1);
    if (!ids.empty()) std::cout << "\nNote: Source CSV direction is preserved; reverse lookup does not imply reciprocal credit approval.\n";
}

int getNumber(const std::string& prompt, int maxValue) {
    const auto input = ask(prompt);
    try {
        std::size_t pos = 0;
        const long value = std::stol(input, &pos);
        if (pos == input.size() && value >= 0 && value <= maxValue)
            return static_cast<int>(value);
    } catch (...) {}
    std::cout << "Invalid selection.\n";
    return -1;
}

void showPlan(const SearchService& service, const ITransferPlan& plan) {
    const auto ids = plan.items();
    std::cout << "\nSaved transfer plan (" << ids.size() << " records):\n";
    for (std::size_t i = 0; i < ids.size(); ++i)
        printRecord(service.at(ids[i]), i + 1);
}

void benchmark(const SearchService& service, const std::string& school) {
    const auto query = ask("Exact course code (e.g. MATH 124): ");
    const auto modeInput = ask("Side to search (1=transfer, 2=equivalent): ");
    if (modeInput != "1" && modeInput != "2") { std::cout << "Invalid choice.\n"; return; }
    const auto mode = modeInput == "1" ? SearchMode::TransferCourse : SearchMode::EquivalentCourse;
    if (courseCodeKey(query, true).empty()) { std::cout << "Please enter a full course code.\n"; return; }
    // Time repeated lookups to avoid relying on a single tiny measurement.
    constexpr int repetitions = 1000;
    std::size_t foundLinear = 0, foundIndex = 0;
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < repetitions; ++i) foundLinear = service.linearExact(query, mode, school).size();
    const auto mid = std::chrono::steady_clock::now();
    for (int i = 0; i < repetitions; ++i) foundIndex = service.search(query, mode, school).size();
    const auto end = std::chrono::steady_clock::now();
    const auto msLinear = std::chrono::duration<double, std::milli>(mid - start).count();
    const auto msIndexed = std::chrono::duration<double, std::milli>(end - mid).count();
    std::cout << std::fixed << std::setprecision(3)
              << "Linear: " << msLinear << " ms / " << repetitions << " lookups, " << foundLinear << " records\n"
              << "Indexed: " << msIndexed << " ms / " << repetitions << " lookups, " << foundIndex << " records\n"
              << "Index construction cost not included; results vary by machine and dataset.\n";
    if (service.linearExact(query, mode, school) != service.search(query, mode, school))
        std::cout << "WARNING: Lookup results differ!\n";
}

void runCli(const SearchService& service) {
    LinkedTransferPlan plan;
    std::vector<std::size_t> lastResults;
    std::string school;
    const auto schools = service.institutions();
    std::cout << "Multi-Institution Course Equivalency and Transfer Planner (C++17)\n"
              << "Loaded " << service.count() << " records from CSV.\n"
              << "All equivalency relationships follow the CSV's stated direction.\n";
    while (true) {
        std::cout << "\nSchool filter: " << (school.empty() ? "ALL" : school) << "\n"
                     "1. Search transfer-side course\n"
                     "2. Search receiving-side course\n"
                     "3. Search keyword\n"
                     "4. Select school filter\n"
                     "5. Show sample records\n"
                     "6. Add result to transfer plan\n"
                     "7. View transfer plan\n"
                     "8. Remove item from plan\n"
                     "9. Export plan to CSV\n"
                     "10. Compare linear vs indexed search\n"
                     "0. Exit\n";
        const auto choice = ask("> ");
        if (choice == "0") { std::cout << "Goodbye!\n"; return; }
        if (choice == "1" || choice == "2" || choice == "3") {
            const auto query = ask("Search text: ");
            const auto mode = choice == "1" ? SearchMode::TransferCourse :
                              choice == "2" ? SearchMode::EquivalentCourse : SearchMode::Keyword;
            lastResults = service.search(query, mode, school);
            printResults(service, lastResults);
        } else if (choice == "4") {
            std::cout << "0) All schools\n";
            for (std::size_t i = 0; i < schools.size(); ++i)
                std::cout << i + 1 << ") " << schools[i] << "\n";
            const int selected = getNumber("School number: ", static_cast<int>(schools.size()));
            if (selected >= 0) { school = selected == 0 ? "" : schools[selected - 1]; lastResults.clear(); }
        } else if (choice == "5") {
            lastResults = service.findAll(school);
            printResults(service, lastResults, 15);
        } else if (choice == "6") {
            if (lastResults.empty()) { std::cout << "Search first to select a course.\n"; continue; }
            const auto count = std::min<std::size_t>(20, lastResults.size());
            const int number = getNumber("Result number (1-" + std::to_string(count) + "): ", static_cast<int>(count));
            if (number == 0) { std::cout << "Choose a result number from 1.\n"; continue; }
            if (number > 0) std::cout << (plan.add(lastResults[number - 1]) ? "Added.\n" : "Already in plan.\n");
        } else if (choice == "7") {
            showPlan(service, plan);
        } else if (choice == "8") {
            const auto ids = plan.items();
            showPlan(service, plan);
            if (ids.empty()) continue;
            const int number = getNumber("Plan item number to remove: ", static_cast<int>(ids.size()));
            if (number == 0) { std::cout << "Choose an item number from 1.\n"; continue; }
            if (number > 0) std::cout << (plan.remove(ids[number - 1]) ? "Removed.\n" : "Not found.\n");
        } else if (choice == "9") {
            const auto path = ask("Output filename (default: my_transfer_plan.csv): ");
            const auto filename = path.empty() ? "my_transfer_plan.csv" : path;
            std::ofstream out(filename, std::ios::binary);
            if (!out) { std::cout << "Cannot write file: " << filename << "\n"; continue; }
            exportPlanCsv(out, service, plan);
            out.close();
            std::cout << (out ? "Exported " + std::to_string(plan.size()) + " records to " + filename + "\n"
                              : "Error while writing output file.\n");
        } else if (choice == "10") {
            benchmark(service, school);
        } else {
            std::cout << "Unknown choice.\n";
        }
    }
}

void usage(const char* app) {
    std::cout << "Usage: " << app << " [--csv FILE]... [--list-schools | --search MODE QUERY [--institution SCHOOL] [--all]]\n"
              << "Modes: transfer, equivalent, keyword\n"
              << "No --search flag starts the interactive program.\n"
              << "More than one --csv appends datasets; without --csv, bundled 210-row CSV is used.\n";
}
} // namespace

int main(int argc, char** argv) {
    try {
        std::vector<std::string> files;
        std::string query, institution;
        SearchMode mode = SearchMode::Keyword;
        bool batch = false, listSchools = false, all = false;
        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--csv" && i + 1 < argc) files.push_back(argv[++i]);
            else if (arg == "--list-schools") listSchools = true;
            else if (arg == "--institution" && i + 1 < argc) institution = argv[++i];
            else if (arg == "--all") all = true;
            else if (arg == "--search" && i + 2 < argc) {
                batch = true;
                std::string type = argv[++i];
                if (type == "transfer") mode = SearchMode::TransferCourse;
                else if (type == "equivalent") mode = SearchMode::EquivalentCourse;
                else if (type == "keyword") mode = SearchMode::Keyword;
                else throw std::runtime_error("Unknown search mode: " + type);
                query = argv[++i];
            } else if (arg == "--help" || arg == "-h") { usage(argv[0]); return 0; }
            else throw std::runtime_error("Invalid argument: " + arg);
        }
        if (files.empty()) files.push_back(COURSE_EQ_DEFAULT_CSV);
        EquivalencyRepository repository;
        for (const auto& file : files) repository.loadFile(file);
        SearchService service(repository.findAll());
        if (listSchools) {
            for (const auto& school : service.institutions()) std::cout << school << "\n";
        } else if (batch) {
            printResults(service, service.search(query, mode, institution), all ? service.count() : 20);
        } else {
            runCli(service);
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
}
