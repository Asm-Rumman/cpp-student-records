#include <iomanip>
#include <iostream>
#include "csv_io.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: records <file.csv> [search-text]\n";
        return 2;
    }
    try {
        RecordBook book = csv_io::loadFile(argv[1]);
        std::cout << "Loaded " << book.size() << " students\n\n";
        std::cout << std::fixed << std::setprecision(1);
        int rank = 1;
        for (const auto& s : (argc >= 3 ? book.searchByName(argv[2]) : book.ranked())) {
            std::cout << rank++ << ". " << std::left << std::setw(16) << s.name()
                      << std::right << std::setw(6) << s.average()
                      << "  grade " << s.letterGrade() << "\n";
        }
        auto avg = book.classAverage();
        if (avg) std::cout << "\nClass average: " << *avg << "\n";
        else std::cout << "\nClass average: n/a (no marks recorded)\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
