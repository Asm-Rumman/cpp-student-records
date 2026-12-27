#pragma once
#include <optional>
#include <string>
#include <vector>
#include "student.h"

// Collection of students with lookup, ranking and statistics.
class RecordBook {
public:
    // Throws std::invalid_argument when the id already exists or name is empty.
    void add(const Student& s);
    bool remove(int id);
    Student* find(int id);
    const Student* find(int id) const;

    size_t size() const { return students_.size(); }
    const std::vector<Student>& all() const { return students_; }

    std::vector<Student> ranked() const;                 // highest average first
    std::vector<Student> searchByName(const std::string& part) const;  // case-insensitive
    std::optional<double> classAverage() const;          // empty when no student has marks

private:
    std::vector<Student> students_;
};
