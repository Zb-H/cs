#include "Course.h"
#include "CsvEquivalencyReader.h"
#include "EquivalencySearchEngine.h"
#include "ResultExporter.h"
#include "TextUtil.h"

#include <cstdlib>

// Keep assertions active in Release builds as well as Debug builds.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

int main() {
    assert(TextUtil::cleanSchoolName("UNIVERSITY OF WASHINGTON COURSE DESCRIPTIONS")
           == "UNIVERSITY OF WASHINGTON");
    assert(TextUtil::expandSchoolAlias("SeattleU") == "SEATTLE UNIVERSITY");
    assert(TextUtil::expandSchoolAlias("BC") == "BELLEVUE COLLEGE");
    assert(TextUtil::expandSchoolAlias("UWB") == "UNIVERSITY OF WASHINGTON BOTHELL");
    assert(TextUtil::normalizeCompact("CSE 142") == "CSE142");

    Course bc("Bellevue College", "CS 210 FUNDAMENTALS OF COMPUTER SCIENCE I (5)");
    Course uw("University of Washington", "CSE 142 COMPUTER PROGRAMMING I (4)");
    assert(bc.getCourseCode() == "CS 210");
    assert(bc.getCredit() == "5");
    assert(bc.getTitle() == "FUNDAMENTALS OF COMPUTER SCIENCE I");
    assert(Course("UW", "B BIO 180 SOME CLASS (4-5)").getCourseCode() == "B BIO 180");
    assert(Course("UW", "MATH& 151 CALCULUS (5)").getCourseCode() == "MATH& 151");
    assert(Course("UW", "MATH 1 ABC (3.5)").getCredit() == "3.5");
    assert(Course("UW", "UNLISTED TEXT").getCourseCode() == "UNLISTED");

    EquivalencySearchEngine engine;
    std::vector<CourseEquivalency> records;
    records.emplace_back(bc, uw, "Programming", "1/1/2007", "", "test.csv");
    engine.addAll(std::move(records));
    assert(engine.size() == 1);
    assert(!engine.searchByKeyword("uw cse142").empty());
    assert(!engine.searchByKeyword("bellevue cs210").empty());
    assert(!engine.searchBySchoolAndCourse("UW", "CSE142").empty());
    assert(!engine.searchBySchoolAndCourse("BC", "CS 210").empty());
    assert(engine.searchBySchoolAndCourse("BC", "CSE142").empty());
    assert(engine.searchBySchoolAndCourse("", "").empty());
    assert(engine.searchByKeyword(" ").empty());
    assert(engine.getSchools().size() == 2);

    const fs::path temp = fs::temp_directory_path() / "course_equivalency_cpp_test.csv";
    {
        std::ofstream out(temp, std::ios::binary);
        out << "Transfer Institution,Transfer Course,Receive Institution,Equivalent Course,Comments\r\n";
        out << "\"UNIVERSITY OF WASHINGTON\",\"CSE 142 PROGRAMMING (4)\nCSE 143 MORE PROGRAMMING (5)\","
               "BELLEVUE COLLEGE,\"CS 210 INTRO (5)\nCS 211 DATA STRUCTURES (5)\",\"Comment, with \"\"quotes\"\"\"\r\n";
    }
    CsvEquivalencyReader reader;
    auto parsed = reader.readFile(temp);
    assert(parsed.size() == 4); // 2 source courses x 2 equivalent courses
    assert(parsed.front().getComments() == "Comment, with \"quotes\"");
    assert(parsed.front().getLeftCourse().getCourseCode() == "CSE 142");
    assert(parsed.back().getRightCourse().getCourseCode() == "CS 211");
    fs::remove(temp);

    const fs::path bad = fs::temp_directory_path() / "course_equivalency_cpp_bad.csv";
    { std::ofstream out(bad); out << "Bad,Header\nfoo,bar\n"; }
    bool failed = false;
    try { (void)reader.readFile(bad); } catch (const std::runtime_error&) { failed = true; }
    assert(failed);
    fs::remove(bad);

    const auto saved = ResultExporter{}.exportToTextFile("course_equivalency_cpp_test_export", 
                      engine.searchByKeyword("uw cse142"), engine);
    assert(fs::exists(saved));
    { std::ifstream input(saved); std::string firstLine; std::getline(input, firstLine);
      assert(firstLine == "Course Equivalency Search Results"); }
    fs::remove(saved);

#ifdef COURSE_EQUIV_SOURCE_DIR
    fs::path dataDir = fs::path(COURSE_EQUIV_SOURCE_DIR) / "data";
    size_t totalFromProvidedCsv = 0;
    for (const auto& name : {"UW_EQUIVALENCY_LIST.csv", "UWB_EQUIVALENCY_LIST.csv",
                             "UWT_EQUIVALENCY_LIST.csv", "SEATTLEU_EQUIVALENCY_LIST.csv"}) {
        auto loaded = reader.readFile(dataDir / name);
        assert(!loaded.empty());
        totalFromProvidedCsv += loaded.size();
    }
    assert(totalFromProvidedCsv == 586);
#endif
    std::cout << "All C++ tests passed.\n";
}
