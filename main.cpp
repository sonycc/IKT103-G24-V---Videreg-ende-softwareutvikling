#include <iostream>
#include "SQLiteCpp/SQLiteCpp.h"


#include <string>
#include <bitset>

void printBinary(const std::string& str) {
    std::cout << "Binary representation:" << std::endl;
    for (char c : str) {
        std::bitset<8> binary(c);
        std::cout << binary << " ";
    }
    std::cout << std::endl;
}

void printHex(const std::string& str) {
    std::cout << "Hexadecimal representation:" << std::endl;
    for (char c : str) {
        std::cout << std::hex << static_cast<int>(c) << " ";
    }
    std::cout << std::endl;
}


using namespace std;



class SQLiteManager {
public:
    static SQLiteManager& getInstance() {
        static SQLiteManager instance;
        return instance;
    }

    SQLite::Database& getDatabase() {
        return db;
    }

private:
    SQLite::Database db;


    SQLiteManager() : db(R"(C:\Users\sondr\IKT103G24V\prosjekt\RentalCompany_DB.sqlite)", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE) {
        // You can initialize your database here if needed
        // For example, create tables, set up schema, etc.
    }

    ~SQLiteManager() {
        // If you need cleanup tasks when the program ends
    }

    // Disallow copy and assignment
    SQLiteManager(SQLiteManager const&) = delete;
    void operator=(SQLiteManager const&) = delete;
};




// Add cars
void addCars() {


    //init vars

    bool VINCheck = false;
    string VIN;
    string CarBrand;
    string CarModel;
    string CarType;
    string FuelType;
    int KM;

    cout << "Initializing the Vehicle registration wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do{
        cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
        getline(cin, VIN);

        //Check that the VIN is valid
        if (VIN == "exit" or VIN == "Exit" or VIN == "e" or VIN == "E"){
            cout << "Exiting the Vehicle registration wizard" << endl;
            return;
        }
        if(VIN.size() != 17){
            VINCheck = true;
        }else{
            cout << "VIN lenght now valid" << endl;
        }
    } while (!VINCheck);


    cout << "Please enter the cars brand: " << endl;
    getline(cin, CarBrand);

    cout << "Please enter the car model: " << endl;
    getline(cin, CarModel);

    cout << "Please enter the car type: " << endl;
    getline(cin, CarType);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, FuelType);

    cout << "KM on the car: " << endl;
    cin >> KM;
    cin.ignore();


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Cars (VIN, CarBrand, CarModel, CarType, FuelType, KM) VALUES (?, ?, ?, ?, ?, ?)");

    // Bind the values to the parameters
    query.bind(1, VIN);
    query.bind(2, CarBrand);
    query.bind(3, CarModel);
    query.bind(4, CarType);
    query.bind(5, FuelType);
    query.bind(6, KM);

    query.executeStep();
}


// Edit cars
void editCars() {


    //init vars

    bool VINCheck = false;
    bool VINFound = false;
    string VIN;
    string CarBrand;
    string CarModel;
    string CarType;
    string FuelType;
    int KM;

    cout << "Initializing the Vehicle edit wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do {
        do{
            cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
            getline(cin, VIN);

            //Check that the VIN is valid
            if (VIN == "exit" or VIN == "Exit" or VIN == "e" or VIN == "E"){
                cout << "Exiting the Vehicle registration wizard" << endl;
                return;
            }
            if(VIN.size() != 17){
                VINCheck = true;
            }else{
                cout << "VIN lenght now valid" << endl;
            }
        } while (!VINCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where VIN = ?");

        // Bind the values to the parameters
        query.bind(1, VIN);

        if (!query.executeStep()) {
            cout << "No Vehicle with that VIN in database" << endl;
            VINCheck = false;
            // Row(s) found
            // You can fetch the data here if needed
        }else{
            VINFound = true;
        }
    } while (!VINFound);



    cout << "Please enter the cars brand: " << endl;
    getline(cin, CarBrand);

    cout << "Please enter the car model: " << endl;
    getline(cin, CarModel);

    cout << "Please enter the car type: " << endl;
    getline(cin, CarType);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, FuelType);

    cout << "KM on the car: " << endl;
    cin >> KM;
    cin.ignore();


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "UPDATE Cars SET CarBrand = ?, CarModel = ?, CarType = ?, FuelType = ?, KM = ? WHERE VIN = ?");

    // Bind the values to the parameters
    query.bind(6, VIN);
    query.bind(1, CarBrand);
    query.bind(2, CarModel);
    query.bind(3, CarType);
    query.bind(4, FuelType);
    query.bind(5, KM);

    query.executeStep();
}

// Remove cars
void removeCars() {


    //init vars

    bool VINCheck = false;
    bool VINFound = false;
    string VIN;
    string CarBrand;
    string CarModel;
    string CarType;
    string FuelType;
    int KM;

    cout << "Initializing the Vehicle edit wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do {
        do{
            cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
            getline(cin, VIN);

            //Check that the VIN is valid
            if (VIN == "exit" or VIN == "Exit" or VIN == "e" or VIN == "E"){
                cout << "Exiting the Vehicle registration wizard" << endl;
                return;
            }
            if(VIN.size() != 17){
                VINCheck = true;
            }else{
                cout << "VIN lenght now valid" << endl;
            }
        } while (!VINCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where VIN = ?");

        // Bind the values to the parameters
        query.bind(1, VIN);

        if (!query.executeStep()) {
            cout << "No Vehicle with that VIN in database" << endl;
            VINCheck = false;
            // Row(s) found
            // You can fetch the data here if needed
        }else{
            VINFound = true;
        }
    } while (!VINFound);




    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "DELETE FROM Cars WHERE VIN = ?");

    // Bind the values to the parameters
    query.bind(1, VIN);


    query.executeStep();
}

// Add customer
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

// Edit customer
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

// Remove customer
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

// Assign car to customer
void assignCarToCustomer() {

    // Implementation goes here
}

// Unassign car to customer
void unassignCarFromCustomer() {
    // Implementation goes here
}


// Search for customer when (un)assigning a car to a customer
// Currently it can only get out 1 result. need to fix that

int searchCustomer(string option = "None") {

    int searchCriteriaSwitch;
    string searchCriteria = "";
    string searchQuery = "";
    string queryAnswer = "";
    bool searcSuccsess = false;
    bool checker;


    do {
        do {
            cout << "Do you want to Search on?" << endl;
            cout << "1. CustomerNr" << endl;
            cout << "2. Customer Name" << endl;
            cout << "3. Exit" << endl;
            cin >> searchCriteriaSwitch;
            cin.ignore();

            //Check that the VIN is valid
            if (searchCriteriaSwitch == 3) {
                cout << "Exiting the Customer Search..." << endl;
                return 0;
            } else if (searchCriteriaSwitch == 1) {
                cout << "Searching by CustomerNr!" << endl;
                searchCriteria = "CustomerNr";
            } else if (searchCriteriaSwitch == 2) {
                cout << "Searching by Name!" << endl;
                searchCriteria = "Name";
            } else {
                cout << "Invalid input. Try again." << endl;
                searchCriteria = "none";
            }
        } while (searchCriteria == "none");


        cout << "please enter what to search for:" << endl;
        getline(cin, searchQuery);


        string queryString = "SELECT * FROM Customers where " + searchCriteria + " like ?";


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), queryString);


        // Bind the values to the parameters
        query.bind(1, searchQuery);

        if (!query.executeStep()) {
            cout << "No Customer found" << endl;
            // Row(s) found
            // You can fetch the data here if needed
        } else{
            cout << "test" << endl;
            cout
                    << "ID: " << query.getColumn(0).getInt()
                    << ", Name: " << query.getColumn(1).getText()
                    << ", Age: " << query.getColumn(2).getText()
                    << ", ClassA: " << query.getColumn(3).getText()
                    << ", ClassB: " << query.getColumn(4).getText()
                    << ", ClassC: " << query.getColumn(5).getText()
                    << ", ClassD: " << query.getColumn(6).getText()
                    << endl;

            cout << "is this correct? (Y/N)" << endl;
            getline(cin, queryAnswer);


            do {
                if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                    searcSuccsess = true;
                    return query.getColumn(0).getInt();

                }else if(queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n"){
                    cout << "Try again? (Y/N)" << endl;
                    getline(cin, queryAnswer);

                    if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                        continue;
                    }else if(queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n"){
                        return 0;
                    } else{
                        cout << "Unknown command, please try again" << endl;
                        checker = false;
                    }

                } else{
                    cout << "Unknown command, please try again" << endl;
                    checker = false;
                }
            } while (checker);

        }
    } while (!searcSuccsess); //This is always true but i'm leaving it here in case i want to do more after a sucessfull search.
    return 0;

    // Implementation goes here

}


// Search car when (un)assigning a car to a customer
// Currently it can only get out 1 result. need to fix that
string searchCar(string option = "None") {

    int searchCriteriaSwitch;
    string searchCriteria = "";
    string searchQuery = "";
    string queryAnswer = "";
    bool searcSuccsess = false;
    bool checker;


    do {
        do {
            cout << "Do you want to Search on?" << endl;
            cout << "1. VIN" << endl;
            cout << "2. CarBrand" << endl;
            cout << "3. CarModel" << endl;
            cout << "4. CarType" << endl;
            cout << "5. FuelType" << endl;
            cout << "6. Milage(KM)" << endl;
            cout << "7. Exit" << endl;
            cin >> searchCriteriaSwitch;
            cin.ignore();

            //Check that the VIN is valid
            if (searchCriteriaSwitch == 7) {
                cout << "Exiting the Vehicle Search..." << endl;
                return nullptr;
            } else if (searchCriteriaSwitch == 1) {
                cout << "Searching by VIN!" << endl;
                searchCriteria = "VIN";
            } else if (searchCriteriaSwitch == 2) {
                cout << "Searching by CarBrand!" << endl;
                searchCriteria = "CarBrand";
            } else if (searchCriteriaSwitch == 3) {
                cout << "Searching by CarModel!" << endl;
                searchCriteria = "CarModel";
            } else if (searchCriteriaSwitch == 4) {
                cout << "Searching by CarType!" << endl;
                searchCriteria = "CarType";
            } else if (searchCriteriaSwitch == 5) {
                cout << "Searching by FuelType!" << endl;
                searchCriteria = "FuelType";
            } else if (searchCriteriaSwitch == 6) {
                cout << "Searching by Milage/KM!" << endl;
                searchCriteria = "KM";
            } else {
                cout << "Invalid input. Try again." << endl;
                searchCriteria = "none";
            }
        } while (searchCriteria == "none");


        cout << "please enter what to search for:" << endl;
        getline(cin, searchQuery);


        string queryString = "SELECT * FROM Cars where " + searchCriteria + " like ?";


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), queryString);


        // Bind the values to the parameters
        query.bind(1, searchQuery);

        if (!query.executeStep()) {
            cout << "No Cars found" << endl;
            // Row(s) found
            // You can fetch the data here if needed
        } else{
            cout << "test" << endl;
            cout
                    << "VIN: " << query.getColumn(0).getText()
                    << ", CarBrand: " << query.getColumn(1).getText()
                    << ", CarModel: " << query.getColumn(2).getText()
                    << ", CarType: " << query.getColumn(3).getText()
                    << ", FuelType: " << query.getColumn(4).getText()
                    << ", KM: " << query.getColumn(5).getText()
                    << endl;

            cout << "is this correct? (Y/N)" << endl;
            getline(cin, queryAnswer);


            do {
                if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                    searcSuccsess = true;
                    return query.getColumn(0).getText();

                }else if(queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n"){
                    cout << "Try again? (Y/N)" << endl;
                    getline(cin, queryAnswer);

                    if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                        continue;
                    }else if(queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n"){
                        return nullptr;
                    } else{
                        cout << "Unknown command, please try again" << endl;
                        checker = false;
                    }

                } else{
                    cout << "Unknown command, please try again" << endl;
                    checker = false;
                }
            } while (checker);

        }
    } while (!searcSuccsess); //This is always true but i'm leaving it here in case i want to do more after a sucessfull search.
    return nullptr;

    // Implementation goes here

}


// The number of customers
void showStatisticsCustomers() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Customers;");
    while (query.executeStep()) {
        cout
            << "ID: " << query.getColumn(0).getInt()
            << ", Name: " << query.getColumn(1).getText()
            << ", Age: " << query.getColumn(2).getText()
            << ", ClassA: " << query.getColumn(3).getText()
            << ", ClassB: " << query.getColumn(4).getText()
            << ", ClassC: " << query.getColumn(5).getText()
            << ", ClassD: " << query.getColumn(6).getText()
            << endl;
    }
    // Implementation goes here
}

// The number of cars
void showStatisticsCars() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars;");
    while (query.executeStep()) {
        std::cout
                << "VIN: " << query.getColumn(0).getText()
                << ", Car Brand: " << query.getColumn(1).getText()
                << ", Car Model: " << query.getColumn(1).getText()
                << ", Car Type: " << query.getColumn(1).getText()
                << ", Fuel Type: " << query.getColumn(1).getText()
                << ", KM: " << query.getColumn(1).getInt()
                << std::endl;
    }
    // Implementation goes here
}

// The number of active rentals
void showStatisticsActiveRentals() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Rentals WHERE start < DATETIME('now') AND stop > DATETIME('now');");
    while (query.executeStep()) {
        std::cout
                << "RentalID: " << query.getColumn(0).getInt()
                << ", Car: " << query.getColumn(1).getText()
                << ", Customer: " << query.getColumn(1).getText()
                << ", Start: " << query.getColumn(1).getText()
                << ", Stop: " << query.getColumn(1).getText()

                << std::endl;
    }
    // Implementation goes here
}

// The number of completed rentals
void showStatisticsCompletedRentals() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Rentals WHERE start < DATETIME('now') AND stop < DATETIME('now');");
    while (query.executeStep()) {
        std::cout
                << "RentalID: " << query.getColumn(0).getInt()
                << ", Car: " << query.getColumn(1).getText()
                << ", Customer: " << query.getColumn(1).getText()
                << ", Start: " << query.getColumn(1).getText()
                << ", Stop: " << query.getColumn(1).getText()

                << std::endl;
    }
    // Implementation goes here
}

// Show statistics on everything
void showStatistics() {
    showStatisticsCustomers();
    showStatisticsCars();
    showStatisticsActiveRentals();
    showStatisticsCompletedRentals();

    // Implementation goes here
}


// Export all information to a file (JSON, XML or CSV)
void exportToFile() {
    // Implementation goes here
}

// Import all information from a file (JSON, XML or CSV)
void importFromFile() {
    // Implementation goes here
}

//the menu display, sanitize and return int
int mainMenu(){
    int choice;
    cout << "1. Cars" << endl;
    cout << "2. Customers" << endl;
    cout << "3. Rentals" << endl;
    cout << "4. Statistics" << endl;
    cout << "5. Export/Import" << endl;
    cout << "6. exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//5 options

int carMenu(){
    int choice;
    cout << "1. Add Car" << endl;
    cout << "2. Edit Car" << endl;
    cout << "3. Remove Car" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//3 options

int customerMenu(){
    int choice;
    cout << "1. Add Customer" << endl;
    cout << "2. Edit Customer" << endl;
    cout << "3. Remove Customer" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//3 options

int rentalMenu(){
    int choice;
    cout << "1. Assign car to customer" << endl;
    cout << "2. Unassign car from customer" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//3 options

int statisticsMenu(){
    int choice;
    cout << "Show statistics on:" << endl;
    cout << "1. All data" << endl;
    cout << "2. The number of customers" << endl;
    cout << "3. The number of cars" << endl;
    cout << "4. The number of active rentals" << endl;
    cout << "5. The number of completed rentals" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//4 options

int importExportMenu(){
    int choice;
    cout << "1. Import to file" << endl;
    cout << "2. Export to file" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//2 options




//takes the menu int and start the correct funciton
void carMenuSwitch(int choice){
    switch (choice) {
        case 1:
            addCars();
            break;
        case 2:
            editCars();
            break;
        case 3:
            removeCars();
            break;
        case 7:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void customerMenuSwitch(int choice){
    switch (choice) {
        case 1:
            addCustomer();
            break;
        case 2:
            editCustomer();
            break;
        case 3:
            removeCustomer();
            break;
        case 4:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void rentalMenuSwitch(int choice){
    switch (choice) {
        case 1:
            assignCarToCustomer();
            break;
        case 2:
            unassignCarFromCustomer();
            break;
        case 3:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void statisticsMenuSwitch(int choice){
    switch (choice) {
        case 1:
            showStatistics();
            break;
        case 2:
            showStatisticsCustomers();
            break;
        case 3:
            showStatisticsCars();
            break;
        case 4:
            showStatisticsActiveRentals();
            break;
        case 5:
            showStatisticsCompletedRentals();
            break;
        case 6:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void importExportMenuSwitch(int choice){
    switch (choice) {
        case 1:
            importFromFile();
            break;
        case 2:
            exportToFile();
            break;

        case 7:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void mainMenuSwitch(int choice){
    switch (choice) {
        case 1:
            carMenuSwitch(carMenu());
            break;
        case 2:
            customerMenuSwitch(customerMenu());
            break;
        case 3:
            rentalMenuSwitch(rentalMenu());
            break;
        case 4:
            statisticsMenuSwitch(statisticsMenu());
            break;
        case 5:
            importExportMenuSwitch(importExportMenu());
            break;
        case 6:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

int main() {





    std::cout << "Hello, World!" << std::endl;

    int choice;

    do{
        choice = mainMenu();
        mainMenuSwitch(choice);

    } while (choice != 6);


    return 0;
}
