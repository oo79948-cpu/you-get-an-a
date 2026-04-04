#include "gradebook.hpp"
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string>

Student::Student(std::string firstName, std::string lastName, std::string studentID) {
    this->firstName = firstName;
    this->lastName = lastName;
    this->studentID = studentID;
}

Assignment::Assignment(std::string name, int totalPoints) {
    this->name = name;
    this->totalPoints = totalPoints;
}

int Assignment::getTotalPoints() {
    return totalPoints;
}

std::string Student::getFirstName() {
    return firstName;
}

std::string Student::getLastName() {
    return lastName;
}

void Gradebook::add_student(std::string firstName, std::string lastName, std::string studentID) {
    Student student(firstName, lastName, studentID);
    if (students.contains(studentID)) {
        throw std::logic_error("Student already exists");
    }
    students.insert({studentID, student});
}

void Gradebook::add_assignment(std::string name, int totalPoints) {
    Assignment assignment(name, totalPoints);
    if (assignments.contains(name)) {
        throw std::logic_error("Assignment already exists");
    }
    assignments.insert({name, assignment});
}

void Gradebook::enter_grade(std::string studentID, std::string assignmentName, int points) {
    if (!students.contains(studentID)) {
        throw std::logic_error("Unknown student");
    }
    if (!assignments.contains(assignmentName)) {
        throw std::logic_error("Unknown assignment");
    }
    if (!studentGrades.contains(studentID)) {
        std::map<std::string, int> gradesByAssignment;
        studentGrades.insert({studentID, gradesByAssignment});
    }

    auto assignment = assignments.at(assignmentName);
    if (assignment.getTotalPoints() < points) {
        throw std::logic_error("Too many points");
    }
    if (points < 0) {
        throw std::logic_error("Too few points (negative points are not allowed)");
    }

    auto studentGradesByAssignment = studentGrades[studentID];
    if (studentGradesByAssignment.contains(assignmentName)) {
        studentGradesByAssignment[assignmentName] = points;
    } else {
        studentGradesByAssignment.insert({assignmentName, points});
    }
    studentGrades[studentID] = studentGradesByAssignment;
}

void Gradebook::report() {
    std::cout << "Student_Id,Last_Name,First_Name";
    for (auto assignment : assignments) {
        std::cout << "," << assignment.first;
    }
    std::cout << std::endl;

    for (auto student : students) {
        std::cout << student.first << "," << student.second.getLastName() << "," << student.second.getFirstName();
        std::string studentID = student.first;
        for (auto assignment : assignments) {
            std::string grade = "none";
            std::string assignmentName = assignment.first;
            if (studentGrades.contains(studentID) && studentGrades.at(studentID).contains(assignmentName)) {
                auto assignmentGrade = studentGrades.at(studentID).at(assignmentName);
                grade = std::to_string(assignmentGrade);
            }
            std::cout << "," << grade;
        }
        std::cout << std::endl;
    }
}
