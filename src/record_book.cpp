#include "record_book.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}
}  // namespace

void RecordBook::add(const Student& s) {
    if (s.name().empty()) throw std::invalid_argument("name must not be empty");
    if (find(s.id()) != nullptr) throw std::invalid_argument("duplicate student id");
    students_.push_back(s);
}

bool RecordBook::remove(int id) {
    auto it = std::find_if(students_.begin(), students_.end(),
                           [id](const Student& s) { return s.id() == id; });
    if (it == students_.end()) return false;
    students_.erase(it);
    return true;
}

Student* RecordBook::find(int id) {
    for (auto& s : students_) if (s.id() == id) return &s;
    return nullptr;
}

const Student* RecordBook::find(int id) const {
    for (const auto& s : students_) if (s.id() == id) return &s;
    return nullptr;
}

std::vector<Student> RecordBook::ranked() const {
    std::vector<Student> copy = students_;
    std::stable_sort(copy.begin(), copy.end(),
                     [](const Student& a, const Student& b) { return a.average() > b.average(); });
    return copy;
}

std::vector<Student> RecordBook::searchByName(const std::string& part) const {
    std::vector<Student> out;
    std::string needle = lower(part);
    for (const auto& s : students_) {
        if (lower(s.name()).find(needle) != std::string::npos) out.push_back(s);
    }
    return out;
}

std::optional<double> RecordBook::classAverage() const {
    double sum = 0;
    int n = 0;
    for (const auto& s : students_) {
        if (!s.marks().empty()) { sum += s.average(); ++n; }
    }
    if (n == 0) return std::nullopt;
    return sum / n;
}
