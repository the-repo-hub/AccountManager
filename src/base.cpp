//
// Created by debian on 10/4/24.
//
#include "base.h"
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QHeaderView>

TabWidgetBase::TabWidgetBase() : QTabWidget() {

    //tasks tab
    auto *tasksLabel = new QLabel("Tasks table");
    auto *tasksTable = new TasksTable;
    auto *pauseButton = new QPushButton("Pause all");
    auto *stopButton = new QPushButton("Stop all");
    auto *tasksButtonsLayout = new QGridLayout;
    tasksButtonsLayout->addWidget(pauseButton);
    tasksButtonsLayout->addWidget(stopButton);
    auto *tasksLayout = new QVBoxLayout;
    tasksLayout->addWidget(tasksLabel);
    tasksLayout->addWidget(tasksTable);
    tasksLayout->addLayout(tasksButtonsLayout);
    tasksTab->setLayout(tasksLayout);

    //proxies tab
    auto proxiesLabel = new QLabel("Proxies table");
    auto proxiesTable = new ProxiesTable;
    auto proxiesLayout = new QVBoxLayout;
    proxiesLayout->addWidget(proxiesLabel);
    proxiesLayout->addWidget(proxiesTable);
    proxiesTab->setLayout(proxiesLayout);

}

ProxiesTable::ProxiesTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"IP", "Status", "Protocol", "Time (ms)"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

TasksTable::TasksTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"Task", "Status", "Started at"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

StartCancelLayout::StartCancelLayout() : QVBoxLayout() {
    auto *cancelButton = new QPushButton("Cancel");
    auto *startButton = new QPushButton("Start");
    addWidget(cancelButton);
    addWidget(startButton);
}

TabsWidgetAll::TabsWidgetAll() : TabWidgetBase() {
    addTab(proxiesTab, "Proxies");
    addTab(tasksTab, "Tasks");
}