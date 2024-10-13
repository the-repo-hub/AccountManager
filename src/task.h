//
// Created by debian on 10/10/24.
//
#include <iostream>
#ifndef ACCOUNTMANAGER_TASK_H
#define ACCOUNTMANAGER_TASK_H
#include <QString>
#include <QTableWidgetItem>

enum task_type {subscribe, like, create};
enum task_status {running, done, queued};
enum task_section {telegram, instagram, unknown};

class Task {
public:
    QString username;
    QString secondaryUsername;
    QString status;
    QString type;
    QString section;
    Task(task_type type, QString username, QString secondaryUsername, task_status status, task_section section);
};


#endif //ACCOUNTMANAGER_TASK_H
