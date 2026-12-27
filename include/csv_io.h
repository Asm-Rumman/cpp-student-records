#pragma once
#include <string>
#include "record_book.h"

// CSV format: id,name,mark1;mark2;mark3   (marks may be empty)
namespace csv_io {

// Parses CSV text. Throws std::runtime_error with a line number on bad input.
RecordBook parse(const std::string& text);
std::string serialize(const RecordBook& book);

RecordBook loadFile(const std::string& path);              // throws if file cannot be opened
void saveFile(const std::string& path, const RecordBook& book);

}  // namespace csv_io
