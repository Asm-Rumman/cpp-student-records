# cpp-student-records

A small C++17 console program that loads student marks from a CSV file, ranks students by average, assigns letter grades and calculates the class average. It is split into headers, source files and a separate test program, built with a Makefile.

This is a learning project written to practise multi-file C++ design, exceptions, the standard library and writing tests without an external framework.

## Problem it solves

Teachers and trainers often keep marks in a simple spreadsheet and need a quick ranking and grade summary. This tool does that from a plain CSV file and rejects bad data with a clear line number.

## Features

- Student class with validated marks (0 to 100), average and letter grade (A/B/C/D/F).
- RecordBook with add, remove, find, ranking by average, case-insensitive name search and class average.
- CSV reading and writing with comments, blank lines, students with no marks, and line-numbered error messages.
- Duplicate ids and empty names are rejected.
- Custom lightweight test macros (CHECK, CHECK_NEAR, CHECK_THROWS), no external dependency.

## Tech stack

C++17, standard library only, GNU Make, g++ or clang++.

## Project structure

~~~
cpp-student-records/
  include/
    student.h
    record_book.h
    csv_io.h
  src/
    student.cpp
    record_book.cpp
    csv_io.cpp
    main.cpp          command line program
  tests/
    test_framework.h  tiny assertion macros
    test_main.cpp     all tests
  data/sample.csv
  Makefile
~~~

## Setup

~~~
git clone https://github.com/Asm-Rumman/cpp-student-records.git
cd cpp-student-records
make
~~~

You need g++ (or another C++17 compiler) and make.

## Usage

~~~
./build/records data/sample.csv
./build/records data/sample.csv amina     # search by name
make run
~~~

CSV format: one student per line as id,name,marks where marks are separated by semicolons, for example 1,Amina Rahman,88;92;79. Lines starting with # are comments.

Example output (described): the program prints "Loaded 5 students", then a ranked list with each name, average and letter grade (the top of the sample file is Nusrat Jahan with grade A), and finally the class average over students who have marks.

## Running the tests

~~~
make test
~~~

The test program prints how many checks passed and failed, and exits with a non-zero code on failure.

## Limitations and next steps

- Marks are plain numbers; there are no course names or weights.
- Names containing commas are not supported by the simple CSV parser.
- Possible additions: weighted courses, an interactive menu, sorting options, export of a report file.
