#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include "json.hpp"
#include "student.h"
#include <string>

using namespace std;
using json = nlohmann::json;

int main() {
    std::cout << "Hello, World!" << std::endl;

    // elStudentoListo
    list<Student*> students;

    // Read the file
    ifstream file("students.json");

    if (!file.is_open()) {
        cout << "file poopoo" << endl;
        return 1;
    }

    // try to read the JSON (<-- try we will and try we did)

    try {
        // please don't the error
        json jsonData;
        file >> jsonData;

        // check if we can just YEET them into an array
        if (!jsonData.is_array()) {
            // the errror did
            cout << "json did not list" << endl;
            return 2;
        }

        // slap the data into the lista
        for (const auto& studentData : jsonData) {
            Student* student = new Student(
                    studentData["id"],
                    studentData["name"],
                    studentData["age"],
                    studentData["attendance"]
            );

            students.push_back(student);
        }
    }
    catch (const json::parse_error& e) {
        cout << "mission failed: " << e.what() << "; We'll get them next time..." << endl;
        return 99;
    }

    bool showAll = false;
    bool showTask = true;

    // Show the studentos
    if (showAll) {
        for (const auto& student : students) {
            cout << "ID: " << student->id << endl;
            cout << "Name: " << student->name << endl;
            cout << "Age: " << student->age << endl;
            cout << "Attendance: " << student->attendance << endl;
        }
    }

    if (showTask) {
        string youngestName;
        int youngestAge = 9999;
        string oldestName;
        int oldestAge = 0;
        int sumAge = 0;

        // The youngest student
        for (const auto& student : students) {
            if (student->age < youngestAge) {
                youngestAge = student->age;
                youngestName = student->name;
            }
            if (student->age > oldestAge) {
                oldestAge = student->age;
                oldestName = student->name;
            }
            sumAge += student->age;
        }

        cout << "Youngest: " << youngestName << endl;
        cout << "Oldest: " << oldestName << endl;
        cout << "Average age: " << floor(sumAge / students.size()) << endl;

        // Every student with an attendance lower than 30.
        for (const auto& student : students) {
            if (student->attendance < 30) {
                cout << "Bad student: " << student->name << endl;
            }
        }
    }

    // Don't forget to free the allocated memory
    for (const auto& student : students) {
        delete student;
    }

    return 0;
}