#pragma once

#include "CourseEquivalency.h"
#include <cstddef>

// Stores an index into the engine's vector: avoids copying equivalencies for every match.
struct SearchResult {
    size_t index;
    int score;
};
