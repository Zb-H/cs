# C++ Class Diagram

```mermaid
classDiagram
    class Course {
        -string school_
        -string rawCourseText_
        -string courseCode_
        -string title_
        -string credit_
        +getSchool() string
        +getCourseCode() string
        +getTitle() string
        +getCredit() string
        +getSearchText() string
    }
    class CourseEquivalency {
        -Course leftCourse_
        -Course rightCourse_
        -string comments_
        -string beginDate_
        -string endDate_
        -string sourceFile_
        +formatResult(number) string
        +getSearchText() string
    }
    class CsvEquivalencyReader {
        +readFile(path) vector~CourseEquivalency~
    }
    class EquivalencySearchEngine {
        -vector~CourseEquivalency~ equivalencies_
        +addAll(records) void
        +searchByKeyword(query) vector~SearchResult~
        +searchBySchoolAndCourse(school, course) vector~SearchResult~
        +getSchools() vector~string~
    }
    class SearchResult {
        +size_t index
        +int score
    }
    class ResultExporter {
        +exportToTextFile(filename, results, engine) path
    }
    class TextUtil {
        <<utility namespace>>
        +normalizeWords(text) string
        +normalizeCompact(text) string
        +cleanSchoolName(text) string
        +expandSchoolAlias(text) string
    }
    CourseEquivalency *-- "2" Course
    EquivalencySearchEngine *-- "many" CourseEquivalency
    EquivalencySearchEngine ..> SearchResult
    CsvEquivalencyReader ..> CourseEquivalency
    ResultExporter ..> EquivalencySearchEngine
    Course ..> TextUtil
```

`main.cpp` controls CLI flow. A `SearchResult` stores an index rather than owning a copied equivalency, so search and export operate on the data owned by the engine.
