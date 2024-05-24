//
// Created by sondr on 07/05/2024.
//

#include "helperFuncts.h"


using namespace std;

string getDate(){
    // Get the current time
    time_t currentTime = time(nullptr);

    // Convert the current time to a string representation
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", localtime(&currentTime));

    // Output the current date
    //cout << "Current date: " << buffer << endl;

    return buffer;
}



Customer searchCustomer() {

    Customer customer;

    int searchCriteriaSwitch;
    string searchCriteria;
    string searchQuery;
    string queryAnswer;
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

        nextCustomer:
        if (!query.executeStep()) {
            cout << "No Customer found" << endl;
            // Row(s) found
            // You can fetch the data here if needed
        } else{

            customer.setCustomerNr(query.getColumn(0).getInt());
            customer.setName(query.getColumn(1).getText());
            customer.setAge(query.getColumn(2).getInt());
            customer.setClassA(query.getColumn(3).getText());
            customer.setClassB(query.getColumn(4).getText());
            customer.setClassC(query.getColumn(5).getText());
            customer.setClassD(query.getColumn(6).getText());

            customer.printAttributes();



            cout << "is this correct? (Y/N)" << endl;
            getline(cin, queryAnswer);


            do {
                if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                    searcSuccsess = true;   //never used error, Leaving in case it is used for other things
                    return query.getColumn(0).getInt();

                }else if(queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n"){
                    cout << "Try again? (Y/N)" << endl;
                    getline(cin, queryAnswer);

                    if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                        //hate goto but why not.
                        goto nextCustomer;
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


}


// Search car when (un)assigning a car to a customer
// Currently it can only get out 1 result. need to fix that
Car searchCar() {
    Car car;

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
            cout << "7. RegNr" << endl;
            cout << "8. Exit" << endl;
            cin >> searchCriteriaSwitch;
            cin.ignore();

            //Check that the VIN is valid
            if (searchCriteriaSwitch == 7) {
                cout << "Exiting the Vehicle Search..." << endl;
                return Car(0);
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
            } else if (searchCriteriaSwitch == 7) {
                cout << "Searching by RegNr!" << endl;
                searchCriteria = "RegNr";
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
            car.setVIN(query.getColumn(0).getText());
            car.setCarBrand(query.getColumn(1).getText());
            car.setCarModel(query.getColumn(2).getText());
            car.setCarType(query.getColumn(3).getText());
            car.setFuelType(query.getColumn(4).getText());
            car.setKM(query.getColumn(5).getInt());
            car.setRegNr(query.getColumn(6).getText());

            car.printAttributes();


            cout << "is this correct? (Y/N)" << endl;
            getline(cin, queryAnswer);


            do {
                if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                    searcSuccsess = true;
                    return car;

                }else if(queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n"){
                    cout << "Try again? (Y/N)" << endl;
                    getline(cin, queryAnswer);

                    if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y"){
                        continue;
                    }else if(queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n"){
                        return Car(0);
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
    return Car(0);

}


bool checkDATE(const string& date) {
    regex pattern(R"(^(\d{4})-(\d{2})-(\d{2})$)");
    smatch match;

    if (regex_match(date, match, pattern)) {

        int year = stoi(match[1]);
        int month = stoi(match[2]);
        int day = stoi(match[3]);

        if (year >= 1 && year <= 9999 && month >= 1 && month <= 12 && day >= 1 && day <= 31) {
            return true;
        }
    }
    return false;
}