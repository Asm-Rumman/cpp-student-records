#pragma once
#include <string>
#include <vector>

// One student with a list of course marks (0-100).
class Student {
public:
    Student(int id, const std::string& name);

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::vector<double>& marks() const { return marks_; }

    void addMark(double mark);          // throws std::invalid_argument if outside 0..100
    double average() const;             // 0.0 when there are no marks
    char letterGrade() const;           // A (>=80), B (>=70), C (>=60), D (>=50), F otherwise

private:
    int id_;
    std::string name_;
    std::vector<double> marks_;
};
