//
// Created by sondr on 11/03/2024.
//

#ifndef ASSIGNMENT_2_2_STUDENT_H
#define ASSIGNMENT_2_2_STUDENT_H


#include <string>

class Student {
public:
    int age;
    int id;
    std::string name;
    float attendance;

    Student(int studentId, std::string  studentName, int studentAge, float studentAttendance);

};


#endif //ASSIGNMENT_2_2_STUDENT_H
