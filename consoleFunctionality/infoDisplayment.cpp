//
// Created by sondr on 07/05/2024.
//

#include <iostream>
#include "infoDisplayment.h"
#include "SQLiteCpp/Statement.h"
#include "SQLiteManager.h"

using namespace std;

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

}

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
                << ", RegNr: " << query.getColumn(1).getText()
                << std::endl;
    }

}

void showStatisticsActiveRentals() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Rentals WHERE start < DATETIME('now') AND stop > DATETIME('now');");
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
