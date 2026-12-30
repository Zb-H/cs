#pragma once

#include <istream>
#include <ostream>
#include <string>
#include <vector>

// Handles quoted commas, escaped quotes, CRLF, and quoted newlines.
std::vector<std::vector<std::string>> readCsv(std::istream& input);
void writeCsvRow(std::ostream& output, const std::vector<std::string>& cells);
