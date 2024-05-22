cmake_minimum_required(VERSION 3.26)
project(prosjekt)

set(CMAKE_CXX_STANDARD 17)

# SQLite library
add_library(sqlite3 sqlite3/sqlite3.c)
target_include_directories(sqlite3 PUBLIC sqlite3)

if (UNIX)
    target_link_libraries(sqlite3 pthread dl)
endif (UNIX)

# SQLiteCpp library
add_library(sqlitecpp
        sqlitecpp/src/Backup.cpp
        sqlitecpp/src/Column.cpp
        sqlitecpp/src/Database.cpp
        sqlitecpp/src/Exception.cpp
        sqlitecpp/src/Savepoint.cpp
        sqlitecpp/src/Statement.cpp
        sqlitecpp/src/Transaction.cpp
)

target_include_directories(sqlitecpp PUBLIC sqlitecpp/include)
target_link_libraries(sqlitecpp sqlite3)

# Program executable
add_executable(prosjekt main.cpp
        consoleFunctionality/Helpers/debugs.cpp
        consoleFunctionality/Helpers/debugs.h
        consoleFunctionality/SQLiteManager.cpp
        consoleFunctionality/SQLiteManager.h
        consoleFunctionality/Helpers/helperFuncts.cpp
        consoleFunctionality/Helpers/helperFuncts.h
        consoleFunctionality/SQLiteManager.cpp
        consoleFunctionality/SQLiteManager.h
        consoleFunctionality/Helpers/helperFuncts.cpp
        consoleFunctionality/Objects/carStuff.cpp
        consoleFunctionality/Objects/carStuff.h
        consoleFunctionality/Objects/customerStuff.cpp
        consoleFunctionality/Objects/customerStuff.h
        consoleFunctionality/Helpers/infoDisplayment.cpp
        consoleFunctionality/Helpers/infoDisplayment.h
        consoleFunctionality/menuStuff.cpp
        consoleFunctionality/menuStuff.h
        consoleFunctionality/Objects/bookingStuff.cpp
        consoleFunctionality/Objects/bookingStuff.h
        consoleFunctionality/Helpers/importExportStuff.cpp
        consoleFunctionality/Helpers/importExportStuff.h
        consoleFunctionality/Services/carService.cpp
        consoleFunctionality/Services/carService.h
        consoleFunctionality/Services/customerService.cpp
        consoleFunctionality/Services/customerService.h
        consoleFunctionality/Services/bookingService.cpp
        consoleFunctionality/Services/bookingService.h
)
target_link_libraries(prosjekt sqlite3 sqlitecpp)


configure_file(${CMAKE_CURRENT_SOURCE_DIR}/RentalCompany_DB.sqlite ${CMAKE_CURRENT_BINARY_DIR}/RentalCompany_DB.sqlite COPYONLY)
