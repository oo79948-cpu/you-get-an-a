#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>

#include "../src/gradebook.hpp"

TEST_CASE("Two students with the same name can be added") {
    Gradebook gradebook;
    gradebook.add_student("Bob", "Bobberson", "ABC123");
    REQUIRE_NOTHROW(gradebook.add_student("Bob", "Bobberson", "DBC123"));
}

TEST_CASE("Two students with the same ID cannot be added") {
    Gradebook gradebook;
    gradebook.add_student("Bob", "Bobberson", "ABC123");
    REQUIRE_THROWS(gradebook.add_student("Ted", "Bobberson", "ABC123"));
}

TEST_CASE("Two assignments cannot have to same name") {
    Gradebook gradebook;
    gradebook.add_assignment("Lab 1", 50);
    REQUIRE_THROWS(gradebook.add_assignment("Lab 1", 49));
}

TEST_CASE("You cannot assign a grade higher than the maximum points of an assignment") {
    Gradebook gradebook;
    gradebook.add_assignment("Lab 1", 50);
    REQUIRE_THROWS(gradebook.add_assignment("Lab 1", 49));
}

TEST_CASE("You cannot assign a grade lower than 0") {
    Gradebook gradebook;
    gradebook.add_student("Bob", "Bobberson", "ABC123");
    gradebook.add_assignment("Lab 1", 50);
    REQUIRE_THROWS(gradebook.enter_grade("ABC123", "Lab 1", -1));
}

TEST_CASE("You can regrade a student's grade for an assignment") {
    Gradebook gradebook;
    gradebook.add_student("Bob", "Bobberson", "ABC123");
    gradebook.add_assignment("Lab 1", 50);
    gradebook.enter_grade("ABC123", "Lab 1", 40);
    REQUIRE_NOTHROW(gradebook.enter_grade("ABC123", "Lab 1", 45));
}
