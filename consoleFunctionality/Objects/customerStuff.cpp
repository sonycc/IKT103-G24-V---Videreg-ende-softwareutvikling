//
// Created by sondr on 07/05/2024.
//


#include "customerStuff.h"


using namespace std;

Customer::Customer(int custsomerNr,
                   string name,
                   int age,
                   string classA,
                   string classB,
                   string classC,
                   string classD)
                   :
                   CustomerNr(custsomerNr),
                   Name(name),
                   Age(age),
                   ClassA(classA),
                   ClassB(classB),
                   ClassC(classC),
                   ClassD(classD){}

// Getters
int Customer::getCustomerNr() const {
    return CustomerNr;
}
string Customer::getName() const {
    return Name;
}
int Customer::getAge() const {
    return Age;
}
string Customer::getClassA() const {
    return ClassA;
}
string Customer::getClassB() const {
    return ClassB;
}
string Customer::getClassC() const {
    return ClassC;
}
string Customer::getClassD() const {
    return ClassD;
}



//s\Setters
void Customer::setCustomerNr(int customerNr) {
    CustomerNr = customerNr;
}
void Customer::setName(string name) {
    Name = name;
}
void Customer::setAge(int age) {
    Age = age;
}
void Customer::setClassA(string classA) {
    ClassA = classA;
}
void Customer::setClassB(string classB) {
    ClassB = classB;
}
void Customer::setClassC(string classC) {
    ClassC = classC;
}
void Customer::setClassD(string classD) {
    ClassD = classD;
}

void Customer::printAttributes() {
    cout <<
         "CustomerNr: " << CustomerNr <<
         ",Name: " << Name <<
         ",Age: " << Age <<
         ",ClassA: " << ClassA <<
         ",ClassB: " << ClassB <<
         ",ClassC: " << ClassC <<
         ",ClassD: " << ClassD <<
     endl;

}
