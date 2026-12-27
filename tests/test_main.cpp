#include <stdexcept>
#include "test_framework.h"
#include "csv_io.h"
#include "record_book.h"
#include "student.h"

static void testStudent() {
    Student s(1, "Test");
    CHECK_NEAR(s.average(), 0.0);
    CHECK(s.letterGrade() == 'F');
    s.addMark(80); s.addMark(90);
    CHECK_NEAR(s.average(), 85.0);
    CHECK(s.letterGrade() == 'A');
    CHECK_THROWS(s.addMark(101), std::invalid_argument);
    CHECK_THROWS(s.addMark(-1), std::invalid_argument);
    Student b(2, "B"); b.addMark(70);
    CHECK(b.letterGrade() == 'B');
    Student d(3, "D"); d.addMark(50);
    CHECK(d.letterGrade() == 'D');
}

static void testBook() {
    RecordBook book;
    Student a(1, "Amina"); a.addMark(90);
    Student b(2, "Bilal"); b.addMark(60);
    Student c(3, "Chandra"); c.addMark(75);
    book.add(a); book.add(b); book.add(c);
    CHECK(book.size() == 3);
    CHECK_THROWS(book.add(Student(1, "Dup")), std::invalid_argument);
    CHECK_THROWS(book.add(Student(9, "")), std::invalid_argument);
    auto r = book.ranked();
    CHECK(r[0].name() == "Amina" && r[2].name() == "Bilal");
    CHECK(book.searchByName("AN").size() == 1);  // only Chandra
    CHECK(book.searchByName("A").size() == 3);
    CHECK(book.find(2) != nullptr);
    CHECK(book.remove(2));
    CHECK(!book.remove(2));
    CHECK(book.find(2) == nullptr);
    CHECK_NEAR(*book.classAverage(), 82.5);
}

static void testEmptyAverage() {
    RecordBook book;
    CHECK(!book.classAverage().has_value());
    book.add(Student(1, "NoMarks"));
    CHECK(!book.classAverage().has_value());
}

static void testCsv() {
    RecordBook book = csv_io::parse("# comment\n1,Amina,90;80\n2,Bilal,\n\n3,Chandra,70\n");
    CHECK(book.size() == 3);
    CHECK_NEAR(book.find(1)->average(), 85.0);
    CHECK(book.find(2)->marks().empty());
    RecordBook again = csv_io::parse(csv_io::serialize(book));
    CHECK(again.size() == 3);
    CHECK_NEAR(again.find(3)->average(), 70.0);
}

static void testCsvErrors() {
    CHECK_THROWS(csv_io::parse("x,Name,50\n"), std::runtime_error);
    CHECK_THROWS(csv_io::parse("1,Name,abc\n"), std::runtime_error);
    CHECK_THROWS(csv_io::parse("1,Name,150\n"), std::runtime_error);
    CHECK_THROWS(csv_io::parse("1,A,50\n1,B,60\n"), std::runtime_error);
    CHECK_THROWS(csv_io::parse("justonecolumn\n"), std::runtime_error);
    CHECK_THROWS(csv_io::loadFile("/no/such/file.csv"), std::runtime_error);
    try { csv_io::parse("1,A,50\nbad\n"); }
    catch (const std::runtime_error& e) { CHECK(std::string(e.what()).find("line 2") == 0); }
}

int main() {
    testStudent();
    testBook();
    testEmptyAverage();
    testCsv();
    testCsvErrors();
    std::cout << g_passed << " checks passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
