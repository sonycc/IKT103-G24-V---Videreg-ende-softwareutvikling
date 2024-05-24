//
// Created by sondr on 07/05/2024.
//

#include <iostream>
#include <list>
#include "infoDisplayment.h"
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"
#include "../Objects/carStuff.h"
#include "../Services/carService.h"
#include "../Objects/customerStuff.h"
#include "../Services/customerService.h"
#include "../Objects/bookingStuff.h"
#include "../Services/bookingService.h"


using namespace std;

void showStatisticsCustomers() {
    list <Customer>customerList = CustomerService::listAllCustomersInDB();
    for (Customer& customer : customerList) {
        customer.printAttributes();
    }
}

void showStatisticsCars() {
    list <Car>carList = CarService::listAllCarsInDB();
    for (Car& car : carList) {
        car.printAttributes();
    }
}

void showStatisticsActiveRentals() {
    list <Booking>rentalList = BookingService::listAllBookingInDB();
    for (Booking& car : rentalList) {
        car.printAttributes();
    }
}

void showStatisticsCompletedRentals() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Rentals WHERE start < DATETIME('now') AND stop < DATETIME('now');");
    while (query.executeStep()) {
        cout
                << "RentalID: " << query.getColumn(0).getInt()
                << ", Car: " << query.getColumn(1).getText()
                << ", Customer: " << query.getColumn(1).getText()
                << ", Start: " << query.getColumn(1).getText()
                << ", Stop: " << query.getColumn(1).getText()
                << std::endl;
    }

}

void showAllStatistics() {
    showStatisticsCustomers();
    showStatisticsCars();
    showStatisticsActiveRentals();
    showStatisticsCompletedRentals();
}
