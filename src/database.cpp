#include <QDebug>
#include <sqlite3.h>
#include "database.h"

// segment - ru,en,world
// section - insta, tg, etc.

DataBase::DataBase() {
    sqlite3_open("base.db", &db);
    char* query = "CREATE TABLE IF NOT EXISTS Tasks("
                        "ID INT PRIMARY KEY NOT NULL, "
                        "type VARCHAR(255) NOT NULL, "
                        "username VARCHAR(255) NOT NULL, "
                        "secondary_username VARCHAR(255), "
                        "status VARCHAR(255) NOT NULL, "
                        "section VARCHAR(255) NOT NULL);";
    char *errMsg;
    int rc = sqlite3_exec(db, query, nullptr, nullptr, &errMsg);
    qDebug() << errMsg;
    query = "CREATE TABLE IF NOT EXISTS Instagram_users("
           "ID INT PRIMARY KEY NOT NULL, "
           "full_name VARCHAR(255) NOT NULL, "
           "username VARCHAR(255) NOT NULL, "
           "posts INT NOT NULL, "
           "subscribers INT NOT NULL, "
           "segment VARCHAR(255) NOT NULL, "
           "last_access VARCHAR(255) NOT NULL);";
    rc = sqlite3_exec(db, query, nullptr, nullptr, &errMsg);
    qDebug() << errMsg;
}

void DataBase::close() {
    sqlite3_close(db);
}