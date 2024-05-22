//
// Created by sondr on 07/05/2024.
//

#include <string>
#include <iostream>
#include "customerStuff.h"
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"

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


//Customer stuff
void addCustomer() {
    //init vars
    string Name;
    string Age;
    string ClassA;
    string ClassB;
    string ClassC;
    string ClassD;

    cout << "Initializing the Customer registration wizard..." << endl;
    cout << "Welcome!" << endl;


    cout << "Please enter the customer name: " << endl;
    getline(cin, Name);

    cout << "Please enter the customer age: " << endl;
    getline(cin, Age);

    cout << "Please enter class A Certificates: " << endl;
    getline(cin, ClassA);

    cout << "Please enter class B Certificates: " << endl;
    getline(cin, ClassB);

    cout << "Please enter class C Certificates: " << endl;
    getline(cin, ClassC);

    cout << "Please enter class D Certificates: " << endl;
    getline(cin, ClassD);


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Customers (Name, Age, ClassA, ClassB, ClassC, ClassD) VALUES (?, ?, ?, ?, ?, ?)");

    // Bind the values to the parameters
    query.bind(1, Name);
    query.bind(2, Age);
    query.bind(3,ClassA);
    query.bind(4, ClassB );
    query.bind(5, ClassC);
    query.bind(6, ClassD);

    query.executeStep();
}

void editCustomer() {
    //init vars
    bool CustomerNrCheck = false;
    bool CustomerNrFound = false;
    string CustomerNr;
    string Name;
    string Age;
    string ClassA;
    string ClassB;
    string ClassC;
    string ClassD;


    cout << "Initializing the customer edit wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do {
        do{
            cout << "Please insert the customer nr or 'Exit': " << endl;
            getline(cin, CustomerNr);

            //Check that the VIN is valid
            if (CustomerNr == "exit" or CustomerNr == "Exit" or CustomerNr == "e" or CustomerNr == "E"){
                cout << "Exiting the customers wizard" << endl;
                return;
            }
            else{
                CustomerNrCheck = true;
            }
        } while (!CustomerNrCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Customers where CustomerNr = ?");

        // Bind the values to the parameters
        query.bind(1, CustomerNr);

        if (!query.executeStep()) {
            cout << "No Customer with that Nr in database" << endl;
            CustomerNrCheck = false;

        }else{
            CustomerNrFound = true;
        }
    } while (!CustomerNrFound);



    cout << "Please enter the name: " << endl;
    getline(cin, Name);


    cout << "Please enter the age: " << endl;
    cin >> Age;
    cin.ignore();

    cout << "Please state customers Class A certificate status: " << endl;
    getline(cin, ClassA);

    cout << "Please state customers Class B certificate status: " << endl;
    getline(cin, ClassB);

    cout << "Please state customers Class C certificate status: " << endl;
    getline(cin, ClassC);

    cout << "Please state customers Class D certificate status: " << endl;
    getline(cin, ClassD);


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "UPDATE Customers SET Name = ?, Age = ?, ClassA = ?, ClassB = ?, ClassC = ?, ClassD = ? WHERE CustomerNr = ?");

    // Bind the values to the parameters
    query.bind(7, CustomerNr);
    query.bind(1, Name);
    query.bind(2, Age);
    query.bind(3, ClassA);
    query.bind(4, ClassB);
    query.bind(5, ClassC);
    query.bind(6, ClassD);


    query.executeStep();
}

void removeCustomer() {
    //init vars
    bool CustomerNrCheck = false;
    bool CustomerNrFound = false;
    string CustomerNr;
    string Name;
    string Age;
    string ClassA;
    string ClassB;
    string ClassC;
    string ClassD;


    cout << "Initializing the customer edit wizard..." << endl;
    cout << "Welcome!" << endl;




    do {
        do{
            cout << "Please insert the customer nr or 'Exit': " << endl;
            getline(cin, CustomerNr);

            //Check that the CustomerNr is valid
            if (CustomerNr == "exit" or CustomerNr == "Exit" or CustomerNr == "e" or CustomerNr == "E"){
                cout << "Exiting the customer registration wizard" << endl;
                return;
            }
            else{
                CustomerNrCheck = true;
            }
        } while (!CustomerNrCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Customers where CustomerNr = ?");

        // Bind the values to the parameters
        query.bind(1, CustomerNr);

        if (!query.executeStep()) {
            cout << "No Customer with that CustomerNr in database" << endl;
        }else{
            cout << "Customer with CustomerNr: " << CustomerNr << " found! Proceeding with deletion" << endl;
            CustomerNrFound = true;
        }
    } while (CustomerNrFound);



    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "DELETE FROM Customers WHERE CustomerNr = ?");

    // Bind the values to the parameters
    query.bind(1, CustomerNr);

    query.executeStep();

    cout << "Customer Deleted" << endl;
}

