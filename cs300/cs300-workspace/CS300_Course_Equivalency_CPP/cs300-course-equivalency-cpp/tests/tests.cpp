#include "CourseEquivalency.hpp"
#include "Csv.hpp"
#include "EquivalencyRepository.hpp"
#include "Export.hpp"
#include "SearchService.hpp"
#include "TransferPlan.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef TEST_CSV_PATH
#define TEST_CSV_PATH "data/course_equivalencies.csv"
#endif

namespace {
int tests = 0;
void check(bool value, const std::string& message) {
    ++tests;
    if (!value) throw std::runtime_error("FAIL: " + message);
}

void csvParsing() {
    std::istringstream in("a,b,c\r\n\"one,two\",\"hello \"\"world\"\"\",3\r\n"
                          "\"multi\nline\",2,\r\n");
    const auto rows = readCsv(in);
    check(rows.size() == 3, "CSV row count");
    check(rows[1][0] == "one,two", "CSV quoted comma");
    check(rows[1][1] == "hello \"world\"", "CSV escaped quotes");
    check(rows[2][0] == "multi\nline", "CSV embedded newlines");
    check(rows[2][2].empty(), "CSV trailing blank field");
    std::ostringstream out;
    writeCsvRow(out, {"hi", "a,b", "q\"uote", "new\nline"});
    std::istringstream readBack(out.str());
    const auto roundTrip = readCsv(readBack);
    check(roundTrip.size() == 1 && roundTrip[0][2] == "q\"uote" && roundTrip[0][3] == "new\nline",
          "CSV escaping roundtrip");
    std::istringstream bad("a,b\n\"unclosed,field\n");
    bool threw = false;
    try { readCsv(bad); } catch (const std::runtime_error&) { threw = true; }
    check(threw, "CSV rejects unclosed quotes");
}

void realDataset() {
    EquivalencyRepository repo;
    repo.loadFile(TEST_CSV_PATH);
    SearchService search(repo.findAll());
    check(search.count() == 210, "Real data count");
    const auto names = search.institutions();
    check(names.size() == 2 && names[0] == "BELLEVUE COLLEGE" && names[1] == "UNIVERSITY OF WASHINGTON",
          "Institution labels normalized");
    check(!search.search("MATH 124", SearchMode::TransferCourse).empty(), "UW search");
    check(!search.search("MATH124", SearchMode::TransferCourse).empty(), "Compact course code");
    check(search.search("MATH 124", SearchMode::TransferCourse) == search.search("MATH124", SearchMode::TransferCourse),
          "Spaced and compact codes match");
    check(!search.search("MATH& 151", SearchMode::EquivalentCourse).empty(), "BC search");
    check(!search.search("calculus", SearchMode::Keyword).empty(), "Keyword search");
    check(!search.search("anthropology", SearchMode::Keyword, "BELLEVUE COLLEGE").empty(), "Institution filter");
    check(search.search("", SearchMode::Keyword).size() == 210, "Blank search shows all");
    check(search.search("", SearchMode::Keyword, "SCHOOL NOT PRESENT").empty(), "Unknown school filter");
    check(search.search("MATH 124", SearchMode::TransferCourse) ==
          search.linearExact("MATH124", SearchMode::TransferCourse), "Indexed and linear exact transfer results");
    check(search.search("MATH& 151", SearchMode::EquivalentCourse) ==
          search.linearExact("MATH151", SearchMode::EquivalentCourse), "Indexed and linear equivalent results");
    // Verify the indexed implementation agrees with the linear baseline for
    // each original record's first course code on BOTH sides.
    for (const auto& r : repo.findAll()) {
        for (const auto mode : {SearchMode::TransferCourse, SearchMode::EquivalentCourse}) {
            const auto& field = mode == SearchMode::TransferCourse ? r.transferCourse : r.equivalentCourse;
            const auto key = courseCodeKey(field);
            if (!key.empty())
                check(search.search(key, mode) == search.linearExact(key, mode),
                      "All dataset course keys agree with linear baseline: " + key);
        }
    }
    const auto records = search.findAll();
    check(records.size() == 210, "findAll");
    check(search.at(records.front()).equivalentCredits() > 0, "Credit parsing");
}

void multiSchoolAndPlan() {
    const std::string csv =
        "comments,endDate,transferCourse,receiveInstitution,equivalentCourse,beginDate,transferInstitution\n"
        "\"Includes, lab\",,CS 101 INTRO TO CS (5),BELLEVUE COLLEGE,CS 210 DATA STRUCTURES (5),2021-01-01,SCHOOL ALPHA\n"
        "needs review,2027-12-31,CS 102 ALGORITHMS (5),BELLEVUE COLLEGE,CS 211 ALGORITHMS (5),2020-01-01,SCHOOL BETA\n"
        "more,2026-11-01,CS 101 INTRO TO CS (5),BELLEVUE COLLEGE,CS 211 ALGORITHMS (5),,SCHOOL BETA\n"
        "none,,CS 201 (5) CS 202 (5),BELLEVUE COLLEGE,CS 220 (5),,SCHOOL ALPHA\n";
    std::istringstream in(csv);
    EquivalencyRepository repo;
    repo.loadStream(in);
    SearchService service(repo.findAll());
    check(service.count() == 4, "Synthetic multi school count");
    check(service.institutions().size() == 3, "Synthetic school discovery");
    check(service.search("CS101", SearchMode::TransferCourse).size() == 2, "Multi-school course search");
    check(service.search("CS101", SearchMode::TransferCourse, "SCHOOL ALPHA").size() == 1,
          "Selected institution filtering");
    check(service.search("CS201", SearchMode::TransferCourse).size() == 1 &&
          service.search("CS202", SearchMode::TransferCourse).size() == 1, "Multi course row indexing");
    check(service.search("CS220", SearchMode::EquivalentCourse).size() == 1, "Target course indexing");
    check(service.search("CS211", SearchMode::EquivalentCourse).size() == 2, "One-to-many mapping");
    check(service.search("CS999", SearchMode::EquivalentCourse).empty(), "No false exact matches");
    check(service.search("cs", SearchMode::TransferCourse).size() == 4, "Partial subject search");
    check(service.at(0).comments == "Includes, lab", "Comments preserve comma");
    check(service.at(1).endDate == "2027-12-31", "Preserve dates");
    check(service.search("CS101", SearchMode::TransferCourse) ==
          service.linearExact("CS101", SearchMode::TransferCourse), "Multi-institution index equals baseline");

    LinkedTransferPlan plan;
    ITransferPlan& adt = plan;
    check(adt.add(0) && adt.add(1) && adt.add(3), "Linked plan append");
    check(!adt.add(1), "Plan duplicate refused");
    check(adt.size() == 3 && adt.items() == std::vector<std::size_t>({0,1,3}), "Plan order");
    check(adt.contains(1) && !adt.contains(2), "Plan membership");
    check(adt.remove(1) && adt.items() == std::vector<std::size_t>({0,3}), "Remove middle");
    check(adt.remove(0) && adt.items() == std::vector<std::size_t>({3}), "Remove head");
    check(adt.remove(3) && adt.items().empty(), "Remove tail / empty");
    check(!adt.remove(6) && adt.size() == 0, "Remove missing");
    check(adt.add(0) && adt.add(3), "Reuse plan after removal");
    std::ostringstream out;
    exportPlanCsv(out, service, adt);
    std::istringstream exported(out.str());
    EquivalencyRepository copy;
    copy.loadStream(exported);
    check(copy.findAll().size() == 2 && copy.findAll()[0].comments == "Includes, lab",
          "Export plan CSV and reload");

    // Bad inputs should fail without adding partial data.
    std::istringstream invalid("transferInstitution,transferCourse\nSCHOOL ALPHA,CS 101\n");
    bool threw = false;
    try { repo.loadStream(invalid); } catch (const std::runtime_error&) { threw = true; }
    check(threw && repo.findAll().size() == 4, "Invalid header doesn't mutate repo");
    std::istringstream invalidRow("transferInstitution,transferCourse,receiveInstitution,equivalentCourse,comments,beginDate,endDate\n"
                                  "SCHOOL ALPHA,CS 201,BELLEVUE COLLEGE,CS 101,,,\n"
                                  "SCHOOL ALPHA,CS 202,BELLEVUE COLLEGE\n");
    threw = false;
    try { repo.loadStream(invalidRow); } catch (const std::runtime_error&) { threw = true; }
    check(threw && repo.findAll().size() == 4, "Invalid record doesn't partially append");
}
} // namespace

int main() {
    try {
        csvParsing();
        realDataset();
        multiSchoolAndPlan();
        std::cout << "PASS: " << tests << " checks\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        return 1;
    }
}
