#include <iostream>

#include "SQLiteCpp/SQLiteCpp.h"

using namespace std;


void readAllStudents(SQLite::Database &db) {
    // Create a query
    SQLite::Statement query(db, "SELECT * FROM students");


    //Check if any results came
    if (query.executeStep()){   //query.executeStep() will step into next row.
        // Loop through each row of the result set
        do {
            cout << "id: " << query.getColumn(0)
                 << ", name: " << query.getColumn("name").getText()
                 << ", email: " << query.getColumn("email").getText()
                 << ", year: " << query.getColumn("year").getText()
                 << endl;
        }while (query.executeStep());   //need to have this at the end so that it does not skip over the results
    }
    else{
        cout << "No students found" << endl;
    }
}

void getStudentById(SQLite::Database &db) {
    int id;

    cout << "pick an ID to show" << endl;
    cin >> id;
    // Prepare the query with a placeholder
    SQLite::Statement query(db, "SELECT * FROM students WHERE id = ?");

    query.bind(1, id);
    // Bind the value of 'id' to the placeholder

    //Check if any results came
    if (query.executeStep()){
        // Loop through each row of the result set
        do {
            cout << "id: " << query.getColumn(0)
                 << ", name: " << query.getColumn("name").getText()
                 << ", email: " << query.getColumn("email").getText()
                 << ", year: " << query.getColumn("year").getText()
                 << endl;
        }while (query.executeStep());
    }
    else{
        cout << "No students found" << endl;
    }
}

void addStudent(SQLite::Database &db) {
    //init vars
    string name;
    string email;
    int year;


    //get the vlaues
    cout << "Student name: " << endl;
    getline(cin, name);

    cout << "Student E-Mail: " << endl;
    getline(cin, email);

    cout << "Student year: " << endl;
    cin >> year;


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(db, "INSERT INTO students (name, email, year) VALUES (?, ?, ?)");

    // Bind the values to the parameters
    query.bind(1, name);
    query.bind(2, email);
    query.bind(3, year);


    try{

        // Execute the INSERT query
        cout << query.exec();

        std::cout << "Student record inserted successfully." << std::endl;

        cout << "Added student: id: " << db.getLastInsertRowid() << ", name: " << name << ", email: " << email<< ", year: " << year << endl;

    } catch (const std::exception& e) {
        std::cerr << "SQLite error: " << e.what() << std::endl;
    }
}

void editStudent(SQLite::Database &db) {

    int id;
    string name; // For example
    string email;
    int year;

    cout << "Enter the student ID to edit: ";
    cin >> id;
    cin.get();

    SQLite::Statement testQ(db, "SELECT * FROM students WHERE ID = ?");
    testQ.bind(1, id);

    if (!testQ.executeStep()){
        cout << "Student not found" << endl;
        return;
    }
    cout << "Student name: " << endl;
    getline(cin, name);

    cout << "Student E-Mail: " << endl;
    getline(cin, email);

    cout << "Student year: " << endl;
    cin >> year;
    cin.get();



    // Prepare the UPDATE query with bind parameters
    SQLite::Statement query(db, "UPDATE students SET name = ?, email = ?, year = ? WHERE ID = ?");

    // Bind the values to the parameters
    query.bind(1, name);
    query.bind(2, email);
    query.bind(3, year);
    query.bind(4, id);



    try{

        // Execute the UPDATE query
        query.exec();

        std::cout << "Student was edited successfully" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "SQLite error: " << e.what() << std::endl;
    }
}

void remStudent(SQLite::Database &db) {

    int id;


    cout << "Enter the student ID to delete: ";
    cin >> id;
    cin.get();


    //see if the student excists
    SQLite::Statement testQ(db, "SELECT * FROM students WHERE ID = ?");
    testQ.bind(1, id);

    if (!testQ.executeStep()){
        cout << "Student not found" << endl;
        return;
    }



    // Prepare the DELETE query with bind parameters
    SQLite::Statement query(db, "DELETE FROM students WHERE ID = ?");

    // Bind the values to the parameters

    query.bind(1, id);


    try{

        // Execute the DELETE query
        query.exec();

        std::cout << "Student was removed successfully" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "SQLite error: " << e.what() << std::endl;
    }
}

void search(SQLite::Database &db) {
    string name;

    cout << "Enter the Search criteria: ";
    getline(cin, name);

    SQLite::Statement query(db, "SELECT * FROM Students WHERE name like ?");
    query.bind(1, name);

    try{
        //Check if any results came
        if (query.executeStep()){
            // Loop through each row of the result set
            do {
                // Access columns by index or name
                cout << "id: " << query.getColumn(0)
                     << ", name: " << query.getColumn("name").getText()
                     << ", email: " << query.getColumn("email").getText()
                     << ", year: " << query.getColumn("year").getText()
                     << endl;
            }while (query.executeStep());
        }
        else{
            cout << "Student not found" << endl;
        }

        std::cout << "Student record inserted successfully." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "SQLite error: " << e.what() << std::endl;
    }

}

int dispMenu(){
    int choice;
    cout << "1. Read all students" << endl;
    cout << "2. Get student by id" << endl;
    cout << "3. Add student" << endl;
    cout << "4. Edit student" << endl;
    cout << "5. Remove student" << endl;
    cout << "6. Search" << endl;
    cout << "7. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}


int main() {
    bool debug = false;
    string dbConnectionString;



    try {
        // Open the database

        //if i am running local or testing with autograder
        if (debug){
            dbConnectionString = R"(C:\Users\sondr\IKT103G24V\assignments\solutions\assignment_3_1\school.sqlite)";
        }
        else{
            dbConnectionString = "school.sqlite";

        }

        SQLite::Database db(dbConnectionString, SQLite::OPEN_READWRITE);


        int choice;

        do {
            choice = dispMenu();
            switch (choice) {
                case 1:
                    readAllStudents(db);
                    break;
                case 2:
                    getStudentById(db);
                    break;
                case 3:
                    addStudent(db);
                    break;
                case 4:
                    editStudent(db);
                    break;
                case 5:
                    remStudent(db);
                    break;
                case 6:
                    search(db);
                    break;
                    // Implement cases for edit, remove, search functions
                case 7:
                    cout << "Exiting program." << endl;
                    break;
                default:
                    cout << "Invalid choice. Please try again." << endl;
            }
        } while (choice != 7);


    } catch (exception const& e) {
        cerr << "SQLite error: " << e.what() << endl;
        return EXIT_FAILURE;
    }
    cout << "Hello, World!" << endl;
    return 0;
}








