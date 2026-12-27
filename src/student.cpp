#include "student.h"
#include <numeric>
#include <stdexcept>

Student::Student(int id, const std::string& name) : id_(id), name_(name) {}

void Student::addMark(double mark) {
    if (mark < 0.0 || mark > 100.0) {
        throw std::invalid_argument("mark must be between 0 and 100");
    }
    marks_.push_back(mark);
}

double Student::average() const {
    if (marks_.empty()) return 0.0;
    return std::accumulate(marks_.begin(), marks_.end(), 0.0) / marks_.size();
}

char Student::letterGrade() const {
    double a = average();
    if (a >= 80) return 'A';
    if (a >= 70) return 'B';
    if (a >= 60) return 'C';
    if (a >= 50) return 'D';
    return 'F';
}
