//
// Created by sondr on 07/05/2024.
//

#include <string>
#include <iostream>
#include "customerStuff.h"
#include "SQLiteCpp/Statement.h"
#include "SQLiteManager.h"

using namespace std;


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
            if(CustomerNr.size() != 17){
                CustomerNrCheck = true;
            }else{
                cout << "Customer nr lenght now valid" << endl;
            }
        } while (!CustomerNrCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Customers where CustomerNr = ?");

        // Bind the values to the parameters
        query.bind(1, CustomerNr);

        if (!query.executeStep()) {
            cout << "No Customer with that Nr in database" << endl;
            CustomerNrCheck = false;
            // Row(s) found
            // You can fetch the data here if needed
        }else{
            CustomerNrFound = true;
        }
    } while (!CustomerNrFound);



    cout << "Please enter the name: " << endl;
    getline(cin, Name);


    cout << "Please enter the age: " << endl;
    cin >> Age;
    cin.ignore();

    cout << "Please enter the car type: " << endl;
    getline(cin, ClassA);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, ClassB);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, ClassC);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, ClassD);


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "UPDATE Customers SET Name = ?, Age = ?, ClassA = ?, ClassB = ?, ClassC = ?, ClassD = ?, WHERE CustomerNr = ?");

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
            if(CustomerNr.size() != 17){
                CustomerNrCheck = true;
            }else{
                cout << "Customer nr lenght now valid" << endl;
            }
        } while (!CustomerNrCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where CustomerNr = ?");

        // Bind the values to the parameters
        query.bind(1, CustomerNr);

        if (!query.executeStep()) {
            cout << "No Vehicle with that VIN in database" << endl;
            CustomerNrCheck = false;
            // Row(s) found
            // You can fetch the data here if needed
        }else{
            CustomerNrFound = true;
        }
    } while (CustomerNrFound);




    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "DELETE FROM Customers WHERE CustomerNr = ?");

    // Bind the values to the parameters
    query.bind(1, CustomerNr);


    query.executeStep();
}