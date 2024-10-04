//
// Created by debian on 10/4/24.
//

#ifndef ACCOUNTMANAGER_BASE_H
#define ACCOUNTMANAGER_BASE_H
#endif //ACCOUNTMANAGER_BASE_H
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QMainWindow>

class TasksTable : public QTableWidget {
public:
    explicit TasksTable(int r=0, int c=3);
};

class ProxiesTable : public QTableWidget {
public:
    explicit ProxiesTable(int r=0, int c=4);
};

class TabWidgetBase : public  QTabWidget {
protected:
    QWidget *proxiesTab{new QWidget};
    QWidget *tasksTab{new QWidget};
    TabWidgetBase();
};

class StartCancelLayout : public QVBoxLayout {
public:
    StartCancelLayout();
};

class TabsWidgetAll : public TabWidgetBase {
public:
    TabsWidgetAll();
};


class ServicesLayout : public QVBoxLayout {
    QMainWindow* mainWindow{nullptr};
public:
    explicit ServicesLayout(QMainWindow* m);
private slots:
    void instagram_button_action();
};
