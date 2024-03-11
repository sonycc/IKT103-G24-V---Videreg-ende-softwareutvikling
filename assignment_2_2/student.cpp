//
// Created by sondr on 11/03/2024.
//

#include "student.h"

#include <utility>



Student::Student(int studentId,
                 std::string  studentName,
                 int studentAge,
                 float studentAttendance)
                    :id(studentId),
                    name(std::move(studentName)),
                    age(studentAge),
                    attendance(studentAttendance) {}
