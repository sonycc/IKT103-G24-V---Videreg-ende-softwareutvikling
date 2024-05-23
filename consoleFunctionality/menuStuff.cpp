//
// Created by sondr on 07/05/2024.
//

#include <iostream>
#include "menuStuff.h"
#include "Objects/carStuff.h"
#include "Objects/customerStuff.h"
#include "Objects/bookingStuff.h"
#include "Helpers/infoDisplayment.h"
#include "Helpers/importExportStuff.h"
#include "Services/carService.h"
#include "Services/customerService.h"
#include "Services/bookingService.h"


using namespace std;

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
    cout << "1. Import from file" << endl;
    cout << "2. Export to file" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//2 options


//takes the menu int and start the correct funciton
void carMenuSwitch(int choice){
    Car car;
    switch (choice) {
        case 1:
            car = CarService::addCarWizard();
            if (car.getVIN() == "exit"){
                break;
            }
            CarService::addCarToDB(car);
            break;
        case 2:
            car = CarService::editCarWizard();
            if (car.getVIN() == "exit"){
                break;
            }
            CarService::editCarInDB(car);
            break;
        case 3:
            car = CarService::removeCarWizard();
            if (car.getVIN() == "exit"){
                break;
            }
            CarService::removeCarFromDB(car);
            break;
        case 4:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void customerMenuSwitch(int choice){
    Customer customer;
    switch (choice) {
        case 1:
            customer = CustomerService::addCustomerWizard();
            if (customer.getName() == "exit"){
                break;
            }
            CustomerService::addCustomerToDB(customer);
            break;
        case 2:
            customer = CustomerService::editCustomerWizard();
            if (customer.getName() == "exit"){
                break;
            }
            CustomerService::editCustomerInDB(customer);
            break;
        case 3:
            customer = CustomerService::removeCustomerWizard();
            if (customer.getName() == "exit"){
                break;
            }
            CustomerService::removeCustomerFromDB(customer);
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
    Booking booking;
    switch (choice) {
        case 1:
            booking = BookingService::assignCarToBooking();
            if (booking.getRentalID() == 0){
                break;  //error
            }
            booking = BookingService::assignCustomerToBooking(booking);
            if (booking.getRentalID() == 0){
                break;  //error
            }
            BookingService::sendBookingToSystem(booking);
            break;
        case 2:
            BookingService::unassignCarFromCustomer();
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
            showAllStatistics();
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
        case 3:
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