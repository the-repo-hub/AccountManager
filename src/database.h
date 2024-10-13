//
// Created by debian on 10/13/24.
//

#ifndef ACCOUNTMANAGER_DATABASE_H
#define ACCOUNTMANAGER_DATABASE_H
#include <sqlite3.h>
#include "task.h"

class DataBase {
    sqlite3 *db{nullptr};
public:
    DataBase();
    void close();
    void add_task(Task* task);
    void add_tasks(Task **tasks);
    void add_instagram_user();
    void add_telegram_user();
};


#endif //ACCOUNTMANAGER_DATABASE_H
