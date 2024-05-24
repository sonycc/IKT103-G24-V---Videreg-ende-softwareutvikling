//
// Created by sondr on 07/05/2024.
//

#ifndef PROSJEKT_CUSTOMERSTUFF_H
#define PROSJEKT_CUSTOMERSTUFF_H

#include <string>
#include <iostream>

using namespace std;


class Customer{
private:
    int CustomerNr;
    string Name;
    int Age;
    string ClassA;
    string ClassB;
    string ClassC;
    string ClassD;

public:
    Customer(
        int custsomerNr = -1,
        string name = "",
        int age = -1,
        string classA = "",
        string classB = "",
        string classC = "",
        string classD = ""
        );

    //getters
    int getCustomerNr() const;
    string getName() const;
    int getAge() const;
    string getClassA() const;
    string getClassB() const;
    string getClassC() const;
    string getClassD() const;

    //setters
    void setCustomerNr(int customerNr = -1);
    void setName(string = "");
    void setAge(int age = -1);
    void setClassA(string classA = "");
    void setClassB(string classB = "");
    void setClassC(string classC = "");
    void setClassD(string classD = "");

    void printAttributes();
};



#endif //PROSJEKT_CUSTOMERSTUFF_H
