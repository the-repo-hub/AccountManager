//
// Created by debian on 10/4/24.
//

#ifndef ACCOUNTMANAGER_BASECLASSES_H
#define ACCOUNTMANAGER_BASECLASSES_H
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QMainWindow>

class TasksTable : public QTableWidget {
public:
    explicit TasksTable(int r=0, int c=5);
};

class ProxiesTable : public QTableWidget {
public:
    explicit ProxiesTable(int r=0, int c=4);
};

class TabWidgetBase : public QTabWidget {
protected:
    QWidget *proxiesTab{new QWidget};
    QWidget *tasksTab{new QWidget};
    TabWidgetBase();
};

class TabsWidgetAll : public TabWidgetBase {
public:
    TabsWidgetAll();
};
#endif //ACCOUNTMANAGER_BASECLASSES_H
