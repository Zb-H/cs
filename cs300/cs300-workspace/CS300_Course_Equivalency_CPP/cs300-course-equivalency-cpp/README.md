# CS 300 Course Equivalency and Transfer Planner (C++17)

C++ rewrite and extension of the provided Java/Swing course-equivalency project.
The **CSV was copied unchanged** from the supplied ZIP and currently contains **210 records**.
The app loads any school names appearing in compatible CSV files: its search logic is **not hard-coded to UW**. The bundled sample happens to contain UW and Bellevue College only.

## Build and run (Windows / Linux / macOS)

Requirements: **C++17 compiler** and **CMake >= 3.16**. No extra libraries are required for the CLI.

From this directory:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the CLI:

- Linux/macOS: `./build/course_eq`
- Windows (Visual Studio CMake generator): `build\Debug\course_eq.exe`
- Windows (Ninja/MinGW): `build\course_eq.exe`

Quick non-interactive searches:

```bash
./build/course_eq --search transfer "MATH 124"
./build/course_eq --search equivalent "CS 210"
./build/course_eq --search keyword "calculus"
./build/course_eq --list-schools
./build/course_eq --search transfer "CS 101" --institution "SCHOOL ALPHA"
./build/course_eq --csv data/course_equivalencies.csv --csv path/to/other_bc_export.csv --list-schools
```

**Interactive menu** supports searches, school filters, a custom linked-list course plan, CSV export, and a linear-vs-hash-index benchmark.
A full course code (such as `MATH& 151`, `MATH151`, or `CSE 142`) uses the hash index; general keywords and subject prefixes use flexible linear matching.

## Optional native desktop GUI

The original program uses Java Swing, which cannot be compiled as C++.
An equivalent **Qt6 Widgets** GUI is supplied in `gui/main_qt.cpp`. If Qt6 Widgets is installed, CMake also creates `course_eq_gui`.

For example, on Arch Linux, install `qt6-base`, `cmake`, and a C++ compiler before configuring.
On Windows, install Qt6 Widgets and configure with Qt in `CMAKE_PREFIX_PATH` if CMake cannot find it.
To disable the optional GUI intentionally:

```bash
cmake -S . -B build -DCOURSE_EQ_BUILD_GUI=OFF
```

Open `course_eq_gui` in a desktop environment. It has the original search modes, reset/search buttons, sortable results table, comments, dates, and a newly added institution filter. The transfer plan and benchmark are currently **CLI-only**. The Qt GUI source is included, but was not compiled/tested in the provided build environment (Qt6 is not installed).

## What the C++ code does

| Module | Responsibility |
| --- | --- |
| `CourseEquivalency` | Holds all seven fields of a source CSV row |
| `EquivalencyRepository` | Validates/loads one or more CSV files; supports columns in any order |
| `Csv` | Handles quoted commas, quotes, and embedded line breaks |
| `SearchService` | Course-code hash indexes (`std::unordered_map`), keyword search and school filters |
| `ITransferPlan`, `LinkedTransferPlan` | A custom singly linked-list ADT (insert, remove, iterate) |
| `Export` | Exports chosen mapping records into a valid CSV |
| `main.cpp` | User-facing terminal app and search timing demonstration |
| `gui/main_qt.cpp` | Optional Qt-based native GUI |
| `tests/tests.cpp` | CTest-compatible automated tests (no Google Test required) |

This deliberately uses C++ `std::vector`, `std::unordered_map`, abstract classes, and a manually implemented linked list to demonstrate CS 300 data-structure concepts.

## Supported CSV schema

Each CSV input needs the headers below (order can vary):

```csv
transferInstitution,transferCourse,receiveInstitution,equivalentCourse,comments,beginDate,endDate
```

- File contents, including school names, come from the CSV. Use repeated `--csv FILE` flags to combine multiple compatible files.
- The current BC export labels some UW records with the suffixes `COURSE DESCRIPTIONS` or `UNDERGRADUATE STUDY`; the school filter collapses those display labels into `UNIVERSITY OF WASHINGTON`. It also displays the older `BELLEVUE COMMUNITY COLLEGE` name under `BELLEVUE COLLEGE`. Original row values remain untouched for exported data.
- The **direction of each row is preserved**: a reverse search finds rows mentioning a receiving course; it **does not assert** that the reverse transfer is officially accepted.
- No online scraping, automatic credit approval, or live equivalency verification is performed. Check the school's official guidance and whether dates or course requirements are still current.
- A record can contain *multiple courses on a single side*. Such records remain one mapping, not multiple automatic independent equivalencies.
- Imported files must use the schema above; data from other formats needs conversion to this schema.

## Testing

```bash
ctest --test-dir build --output-on-failure
```

Tests cover the supplied 210-row CSV, code normalization, institution filtering, agreement of indexed and linear exact results, a synthetic dataset spanning three schools, multi-course mappings, robust CSV parsing, erroneous input, linked-list operations, and CSV export/reimport.

## Original Java to C++ mapping

`App.java` -> `src/main.cpp`; `CourseEquivalency.java` -> `CourseEquivalency.hpp/.cpp`;
`EquivalencyRepository.java` -> `EquivalencyRepository.hpp/.cpp`;
`SearchService.java` + `SearchMode.java` -> `SearchService.hpp/.cpp`;
`EquivalencyFrame.java` -> optional `gui/main_qt.cpp`.

New for the CS 300 proposal: multi-institution filtering, course-code indexing, linked-list transfer planner, CSV plan export, and a search algorithm comparison.
