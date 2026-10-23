# Course Equivalency CLI (C++17)

C++17 version of `CourseEquivalencyCLI_v3` (originally Java). Look up Bellevue College course equivalencies using the CSV data from UW Seattle, UW Bothell, UW Tacoma, and Seattle University. No third-party libraries are required.

## Build and run

Open a terminal in **this project's root directory** (the folder with `CMakeLists.txt`).

**Windows (PowerShell, with CMake and a C++ compiler installed):**

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\CourseEquivalencyCLI.exe
```

For single-configuration MinGW builds, the executable is at `.\build\CourseEquivalencyCLI.exe` instead. You can also run the executable directly from your IDE.

**Linux / Arch:**

```bash
cmake -S . -B build
cmake --build build -j
./build/CourseEquivalencyCLI
```

**Without CMake (Linux / MinGW g++):**

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o CourseEquivalencyCLI
./CourseEquivalencyCLI
```

The program searches `data/` automatically. You can optionally pass one or more custom CSV paths:

```bash
./build/CourseEquivalencyCLI my_school.csv another_school.csv
```

## Menu

```text
1. Search by school + course
2. Fuzzy search with one line
3. Show loaded schools
4. Export last search results to txt
5. Exit
```

Examples: `UW` + `CSE 142`, `BC` + `CS210`, `uw cse142`, `bellevue cs210`, `seattleu programming`. Both sides of a relationship are searchable.

CSV columns: `Transfer Institution`, `Transfer Course`, `Receive Institution`, `Equivalent Course`; optional: `Comments`, `Begin Date`, `End Date`. Quoted commas, embedded newlines, and multiple courses in a cell are supported. Each result shows source, credits, dates, comments, and a relevance score. Results are limited to the top 50.

## Run tests (no Google Test)

```bash
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Code layout

- `src/main.cpp`: menu and input validation
- `Course`: represents one course, extracts course code, title and credit
- `CourseEquivalency`: connects two courses, formats results
- `CsvEquivalencyReader`: reads and validates CSV data
- `EquivalencySearchEngine`: bidirectional lookup, score-based fuzzy matching
- `SearchResult`: result index and matching score
- `TextUtil`: school aliases and text normalization
- `ResultExporter`: writes the latest results to `.txt`
- `tests/tests.cpp`: self-contained tests using `assert`

Data is from the user-provided project; the software does **not** verify whether an equivalency remains academically valid. Check with the receiving institution before choosing classes.
