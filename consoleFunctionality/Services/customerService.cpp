//
// Created by sondr on 18/05/2024.
//

#include <iostream>
#include "customerService.h"
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"


Customer CustomerService::addCustomerWizard() {
    //inti Customer
    Customer customer;

    //init vars
    string tempString;
    int tempInt;


    cout << "Initializing the Customer registration wizard..." << endl;
    cout << "Welcome!" << endl;



    cout << "Please enter the customer name: " << endl;
    getline(cin, tempString);
    customer.setName(tempString);

    cout << "Please enter the customer age: " << endl;
    cin >> tempInt;
    cin.ignore();
    customer.setAge(tempInt);

    cout << "Please enter class A Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassA(tempString);

    cout << "Please enter class B Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassB(tempString);

    cout << "Please enter class C Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassC(tempString);

    cout << "Please enter class D Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassD(tempString);

    return customer;



}
Customer CustomerService::editCustomerWizard() {
    //init customer
    Customer customer;

    //init vars
    bool CustomerNrCheck = false;
    bool CustomerNrFound = false;

    string tempString;
    int tempInt;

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
                return Customer(-1, "exit");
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



    cout << "Please enter the customer name: " << endl;
    getline(cin, tempString);
    customer.setName(tempString);

    cout << "Please enter the customer age: " << endl;
    cin >> tempInt;
    cin.ignore();
    customer.setAge(tempInt);

    cout << "Please enter class A Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassA(tempString);

    cout << "Please enter class B Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassB(tempString);

    cout << "Please enter class C Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassC(tempString);

    cout << "Please enter class D Certificates: " << endl;
    getline(cin, tempString);
    customer.setClassD(tempString);

    return customer;

}
Customer CustomerService::removeCustomerWizard() {
    //init Customer
    Customer customer;

    //init vars
    bool CustomerNrCheck = false;
    bool CustomerNrFound = false;

    string tempString;
    int tempInt;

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
            getline(cin, tempString);

            //Check that the CustomerNr is valid
            if (CustomerNr == "exit" or CustomerNr == "Exit" or CustomerNr == "e" or CustomerNr == "E"){
                cout << "Exiting the customer registration wizard" << endl;
                return Customer(-1, "exit");
            }
            else{
                try {
                    tempInt = stoi(tempString);
                    CustomerNrCheck = true;
                } catch (invalid_argument&) {
                    // Not a valid number
                    CustomerNrCheck = false;
                } catch (out_of_range&) {
                    // Number out of range
                    CustomerNrCheck = false;
                }
            }
        } while (!CustomerNrCheck);

        customer.setCustomerNr(tempInt);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Customers where CustomerNr = ?");

        // Bind the values to the parameters
        query.bind(1, customer.getCustomerNr());

        if (!query.executeStep()) {
            cout << "No Customer with that CustomerNr in database" << endl;
        }else{
            cout << "Customer with CustomerNr: " << customer.getCustomerNr() << " found! Proceeding with deletion" << endl;
            CustomerNrFound = true;
        }
    } while (CustomerNrFound);

    return customer;

}

void CustomerService::addCustomerToDB(Customer customer) {
    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Customers (Name, Age, ClassA, ClassB, ClassC, ClassD) VALUES (?, ?, ?, ?, ?, ?)");

    // Bind the values to the parameters
    query.bind(1, customer.getName());
    query.bind(2, customer.getAge());
    query.bind(3, customer.getClassA());
    query.bind(4, customer.getClassB());
    query.bind(5, customer.getClassC());
    query.bind(6, customer.getClassD());

    query.executeStep();
}
void CustomerService::editCustomerInDB(Customer customer) {


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "UPDATE Customers SET Name = ?, Age = ?, ClassA = ?, ClassB = ?, ClassC = ?, ClassD = ? WHERE CustomerNr = ?");

    // Bind the values to the parameters
    query.bind(7, customer.getCustomerNr());
    query.bind(1, customer.getName());
    query.bind(2, customer.getAge());
    query.bind(3, customer.getClassA());
    query.bind(4, customer.getClassB());
    query.bind(5, customer.getClassC());
    query.bind(6, customer.getClassD());


    query.executeStep();
}
void CustomerService::removeCustomerFromDB(Customer customer) {
    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "DELETE FROM Customers WHERE CustomerNr = ?");

    // Bind the values to the parameters
    query.bind(1, customer.getCustomerNr());

    query.executeStep();

    cout << "Customer Deleted" << endl;
}




list<Customer> CustomerService::listAllCustomersInDB() {

    list<Customer> customerlist;

    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Customers;");
    while (query.executeStep()) {
        Customer customer;

        customer.setCustomerNr(query.getColumn(0).getInt());
        customer.setName(query.getColumn(1).getText());
        customer.setAge(query.getColumn(2).getInt());
        customer.setClassA(query.getColumn(3).getText());
        customer.setClassB(query.getColumn(4).getText());
        customer.setClassC(query.getColumn(5).getText());
        customer.setClassD(query.getColumn(6).getText());

        customerlist.push_back(customer);

    }
    return customerlist;
}