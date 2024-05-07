//
// Created by sondr on 07/05/2024.
//

#include "SQLiteManager.h"




void createDB();



SQLiteManager::SQLiteManager() : db(R"(C:\Users\sondr\IKT103G24V\prosjekt\RentalCompany_DB.sqlite)", SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE) {
    // It is possible to initialize the DB here.
    // can do the same as createDB(); might move it in here.
}

SQLiteManager::~SQLiteManager() {
    // This is mostly a place holder if we needed to do cleanupp procedures once we close the connection.
}

SQLiteManager& SQLiteManager::getInstance() {
    static SQLiteManager instance;
    return instance;
}

SQLite::Database& SQLiteManager::getDatabase() {
    return db;
}