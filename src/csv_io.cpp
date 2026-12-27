#include "csv_io.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace csv_io {

namespace {
std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r");
    return s.substr(a, b - a + 1);
}

[[noreturn]] void fail(int line, const std::string& msg) {
    throw std::runtime_error("line " + std::to_string(line) + ": " + msg);
}
}  // namespace

RecordBook parse(const std::string& text) {
    RecordBook book;
    std::istringstream in(text);
    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        if (trim(line).empty() || trim(line)[0] == '#') continue;
        std::vector<std::string> parts;
        std::stringstream ls(line);
        std::string cell;
        while (std::getline(ls, cell, ',')) parts.push_back(trim(cell));
        if (parts.size() < 2) fail(lineNo, "expected id,name,marks");
        int id = 0;
        try { id = std::stoi(parts[0]); } catch (...) { fail(lineNo, "id is not a number"); }
        Student s(id, parts[1]);
        if (parts.size() >= 3 && !parts[2].empty()) {
            std::stringstream ms(parts[2]);
            std::string m;
            while (std::getline(ms, m, ';')) {
                try { s.addMark(std::stod(trim(m))); }
                catch (const std::invalid_argument&) { fail(lineNo, "bad mark '" + trim(m) + "'"); }
            }
        }
        try { book.add(s); }
        catch (const std::invalid_argument& e) { fail(lineNo, e.what()); }
    }
    return book;
}

std::string serialize(const RecordBook& book) {
    std::ostringstream out;
    for (const auto& s : book.all()) {
        out << s.id() << ',' << s.name() << ',';
        for (size_t i = 0; i < s.marks().size(); ++i) {
            if (i) out << ';';
            out << s.marks()[i];
        }
        out << '\n';
    }
    return out.str();
}

RecordBook loadFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("cannot open " + path);
    std::stringstream buf;
    buf << f.rdbuf();
    return parse(buf.str());
}

void saveFile(const std::string& path, const RecordBook& book) {
    std::ofstream f(path);
    if (!f) throw std::runtime_error("cannot write " + path);
    f << serialize(book);
}

}  // namespace csv_io
