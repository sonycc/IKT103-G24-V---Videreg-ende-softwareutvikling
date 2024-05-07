//
// Created by sondr on 07/05/2024.
//

#include "SQLiteManager.h"

SQLiteManager::SQLiteManager() : db(R"(C:\Users\sondr\IKT103G24V\prosjekt\RentalCompany_DB.sqlite)", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE) {
    // You can initialize your database here if needed
    // For example, create tables, set up schema, etc.
}

SQLiteManager::~SQLiteManager() {
    // If you need cleanup tasks when the program ends
}

SQLiteManager& SQLiteManager::getInstance() {
    static SQLiteManager instance;
    return instance;
}

SQLite::Database& SQLiteManager::getDatabase() {
    return db;
}