#ifndef ACCOUNTMANAGER_TASK_H
#define ACCOUNTMANAGER_TASK_H
#include <iostream>

enum task_type {subscribe, like, create};
enum task_status {running, done, queued};
enum task_section {telegram, instagram, unknown};

class Task {
public:
    std::string username;
    std::string secondaryUsername;
    std::string status;
    std::string type;
    std::string section;
    Task(task_type type, std::string username, std::string secondaryUsername, task_status status, task_section section);
};
#endif //ACCOUNTMANAGER_TASK_H
