#ifndef ACCOUNTMANAGER_INSTAGRAM_H
#define ACCOUNTMANAGER_INSTAGRAM_H

//ACCOUNTMANAGER_INSTAGRAM_H

#include <QTableWidget>
#include <QWindow>
#include <QDialog>
#include <QTextEdit>
#include "task.h"
#include "main.h"

class InstagramUser {
public:
    std::string full_name;
    std::string username;
    int posts;
    int subscribers;
    std::string segment;
    std::string last_access;
    InstagramUser(std::string full_name, std::string username, int posts, int subscribers, std::string segment, std::string last_access);
};

class InstagramUserTable : public QTableWidget{
    
public:
    explicit InstagramUserTable(int r, int c);
};

class InstagramTabsWidget : public TabWidgetBase {
public:
    MainWindow* mainWindow{nullptr};
    explicit InstagramTabsWidget(MainWindow* m);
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
    size_t taskBufferLength{0};
public:
    explicit InstagramAddUsersWindow(InstagramTabsWidget *t);
    void closeEvent(QCloseEvent *cls) override;
    void showEvent(QShowEvent *cls) override;
    void set_button_action();
    void add_tasks_button_action();
};

#endif