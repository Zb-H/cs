#include "Csv.hpp"

#include <stdexcept>

std::vector<std::vector<std::string>> readCsv(std::istream& input) {
    std::vector<std::vector<std::string>> rows;
    std::vector<std::string> fields;
    std::string value;
    enum class State { Start, Plain, Quoted, AfterQuote };
    State state = State::Start;
    bool rowStarted = false;

    auto addField = [&]() { fields.push_back(std::move(value)); value.clear(); };
    auto addRow = [&]() {
        addField();
        rows.push_back(std::move(fields));
        fields.clear();
        rowStarted = false;
        state = State::Start;
    };

    char ch;
    while (input.get(ch)) {
        // Preserve embedded newlines inside quoted fields; treat CRLF as one line break.
        if (ch == '\r' && input.peek() == '\n') {
            input.get();
            ch = '\n';
        }
        if (state == State::Quoted) {
            if (ch == '"') state = State::AfterQuote;
            else value.push_back(ch);
            rowStarted = true;
            continue;
        }
        if (state == State::AfterQuote) {
            if (ch == '"') { value.push_back('"'); state = State::Quoted; }
            else if (ch == ',') { addField(); state = State::Start; }
            else if (ch == '\n') addRow();
            else throw std::runtime_error("Invalid character after closing CSV quote");
            continue;
        }
        if (ch == ',') {
            addField();
            state = State::Start;
            rowStarted = true;
        } else if (ch == '\n') {
            // Ignore empty physical lines, not empty fields within rows.
            if (rowStarted || !fields.empty() || !value.empty()) addRow();
            else state = State::Start;
        } else if (ch == '"' && state == State::Start) {
            state = State::Quoted;
            rowStarted = true;
        } else if (ch == '"') {
            throw std::runtime_error("Unexpected CSV quote in unquoted field");
        } else {
            value.push_back(ch);
            rowStarted = true;
            state = State::Plain;
        }
    }
    if (state == State::Quoted) throw std::runtime_error("Unclosed quoted CSV field");
    if (!input.eof() && input.fail()) throw std::runtime_error("Error reading CSV data");
    if (rowStarted || !fields.empty() || !value.empty()) addRow();
    return rows;
}

void writeCsvRow(std::ostream& output, const std::vector<std::string>& cells) {
    for (std::size_t i = 0; i < cells.size(); ++i) {
        if (i) output << ',';
        const auto& field = cells[i];
        const bool quote = field.find_first_of(",\"\r\n") != std::string::npos;
        if (quote) output << '"';
        for (char ch : field) {
            if (ch == '"') output << '"';
            output << ch;
        }
        if (quote) output << '"';
    }
    output << '\n';
}
