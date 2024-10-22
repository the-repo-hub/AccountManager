#include <QDebug>
#include <sqlite3.h>
#include <iostream>
#include "database.h"
#include "task.h"
#include "instagram.h"
// segment - ru,en,world
// section - insta, tg, etc.

DataBase::DataBase() {
    
    sqlite3_open("base.db", &db);
    std::string query = "CREATE TABLE IF NOT EXISTS Tasks("
                  "ID INT PRIMARY KEY NOT NULL, "
                  "type VARCHAR(255) NOT NULL, "
                  "username VARCHAR(255) NOT NULL, "
                  "secondary_username VARCHAR(255), "
                  "status VARCHAR(255) NOT NULL, "
                  "section VARCHAR(255) NOT NULL);";
    char *errMsg;
    int rc = sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg);
    qDebug() << errMsg;
    query = "CREATE TABLE IF NOT EXISTS instagram_users("
            "ID INT PRIMARY KEY NOT NULL, "
            "full_name VARCHAR(255) NOT NULL, "
            "username VARCHAR(255) NOT NULL, "
            "posts INT NOT NULL, "
            "subscribers INT NOT NULL, "
            "segment VARCHAR(255) NOT NULL, "
            "last_access VARCHAR(255) NOT NULL);";
    rc = sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg);
    qDebug() << errMsg;
}

void DataBase::close() {
    sqlite3_close(db);
}

void DataBase::add_tasks(Task **tasks, int length) {
    sqlite3_stmt *stmt;
    std::string sql = "INSERT INTO Task VALUES (?, ?, ?, ?, ?, ?);";
    char *errMsg = nullptr;
    sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, &errMsg);
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    qDebug() << errMsg;
    for (int i=0; i<length; i++) {
        sqlite3_bind_text(stmt, 1, tasks[i]->type.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, tasks[i]->username.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, tasks[i]->secondaryUsername.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, tasks[i]->status.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 5, tasks[i]->section.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_step(stmt);
        sqlite3_reset(stmt);
    }
    sqlite3_finalize(stmt);
    sqlite3_exec(db, "END TRANSACTION;", nullptr, nullptr, &errMsg);
    qDebug() << errMsg;
    sqlite3_free(errMsg);
}

void DataBase::add_instagram_user(InstagramUser *user) {
    sqlite3_stmt *stmt;
    std::string sql = "INSERT INTO Task VALUES (?, ?, ?, ?, ?, ?);";
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    char *errMsg;
    sqlite3_bind_text(stmt, 1, user->full_name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, user->username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, user->posts);
    sqlite3_bind_int(stmt, 4, user->subscribers);
    sqlite3_bind_text(stmt, 5, user->segment.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, user->last_access.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    sqlite3_free(stmt);
}