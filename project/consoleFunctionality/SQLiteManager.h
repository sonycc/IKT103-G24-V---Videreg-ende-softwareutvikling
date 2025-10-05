//
// Created by sondr on 07/05/2024.
//

#ifndef PROSJEKT_SQLITEMANAGER_H
#define PROSJEKT_SQLITEMANAGER_H


#include "SQLiteCpp/Database.h"


//This will create the database if it does not exsits
void createDB();


//The magic butter that makes it so we don't need to inject the DB object through the functions.
//Instead we can just dynamically call it globally using the 'getInstance' and 'getDatabase'
class SQLiteManager {
public:
    static SQLiteManager& getInstance();

    SQLite::Database& getDatabase();

private:
    SQLite::Database db;

    SQLiteManager();
    ~SQLiteManager();

    // Kill duplicates so that we only have one object
    SQLiteManager(SQLiteManager const&) = delete;
    void operator=(SQLiteManager const&) = delete;
};


#endif //PROSJEKT_SQLITEMANAGER_H
