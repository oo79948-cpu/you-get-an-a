#pragma once

#include <map>
#include <string>

class Student {
    std::string firstName;
    std::string lastName;
    std::string studentID;
public:
    Student(std::string firstName, std::string lastName, std::string studentID);
    std::string getFirstName();
    std::string getLastName();
};

class Assignment {
    std::string name;
    int totalPoints;
public:
    Assignment(std::string name, int totalPoints);
    int getTotalPoints();
};

class Gradebook {
    std::map<std::string, Student> students;
    std::map<std::string, Assignment> assignments;
    std::map<std::string, std::map<std::string, int>> studentGrades;
public:
    void add_student(std::string firstName, std::string lastName, std::string studentID);
    void add_assignment(std::string name, int totalPoints);
    void enter_grade(std::string studentID, std::string assignmentName, int points);
    void report();
};
