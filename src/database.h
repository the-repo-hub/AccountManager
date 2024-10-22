#ifndef ACCOUNTMANAGER_DATABASE_H
#define ACCOUNTMANAGER_DATABASE_H
#include <sqlite3.h>

class Task;
class InstagramUser;

class DataBase {
    sqlite3 *db{nullptr};
public:
    DataBase();
    void close();
    void add_tasks(Task **tasks, int length);
    void add_instagram_user(InstagramUser *user);
};


#endif //ACCOUNTMANAGER_DATABASE_H
