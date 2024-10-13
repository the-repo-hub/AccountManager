//
// Created by debian on 10/4/24.
//

#ifndef ACCOUNTMANAGER_INSTAGRAM_H
#define ACCOUNTMANAGER_INSTAGRAM_H

#endif //ACCOUNTMANAGER_INSTAGRAM_H
#include <QTableWidget>
#include <QWindow>
#include <QDialog>
#include <QMainWindow>
#include <QTextEdit>
#include "baseclasses.h"
#include "task.h"


class InstagramUser {
    QString full_name;
    QString username;
    int posts;
    int subscribers;
    QString segment;
    QString last_access;
public:
    InstagramUser(QString full_name, QString username, int posts, int subscribers, QString segment, QString last_access);
};

class InstagramUserTable : public QTableWidget{
    
public:
    explicit InstagramUserTable(int r, int c);
};

class InstagramTabsWidget : public TabWidgetBase {
public:
    QMainWindow* mainWindow{nullptr};
    explicit InstagramTabsWidget(QMainWindow* m);
};

class InstagramSubscribersWindow : public QDialog{
    InstagramTabsWidget *tabsWidget{nullptr};
public:
    explicit InstagramSubscribersWindow(InstagramTabsWidget *t);
    void closeEvent(QCloseEvent *cls) override;
    void showEvent(QShowEvent *cls) override;
};

class InstagramAddUsersWindow : public QDialog {
    QTextEdit *textArea{nullptr};
    InstagramTabsWidget *tabsWidget{nullptr};
    TasksTable *tasksTable{nullptr};
    QPushButton *addTasksButton{nullptr};
    Task **tasksBuffer{nullptr};
    int taskBufferLength{0};
public:
    explicit InstagramAddUsersWindow(InstagramTabsWidget *t);
    void closeEvent(QCloseEvent *cls) override;
    void showEvent(QShowEvent *cls) override;
    void set_button_action();
};