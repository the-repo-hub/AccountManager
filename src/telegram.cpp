#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include "telegram.h"

TelegramTabsWidget::TelegramTabsWidget(QWidget *m) : mainWindow(m), TabWidgetBase() {
    auto *telegramUsersLayout = new TelegramUsersTabLayout;
    auto *telegramWidget = new QWidget;
    telegramWidget->setLayout(telegramUsersLayout);
    addTab(telegramWidget, "Users");
    addTab(proxiesTab, "Proxies");
    addTab(tasksTab, "Tasks");
}

TelegramUsersTable::TelegramUsersTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"Full name", "Username", "Subscribers", "Segment", "Last access"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

TelegramUsersTabLayout::TelegramUsersTabLayout() : QVBoxLayout() {
    auto *telegramLabel = new QLabel("Users table");
    auto *telegramTable = new TelegramUsersTable(0,5);
    auto *operationsLabel = new QLabel("Operations sector");
    auto *subscribeButton = new QPushButton("Subscribers");
    auto *likesButton = new QPushButton("Likes");

    auto *buttonsLayout = new QGridLayout;
    buttonsLayout->addWidget(subscribeButton);
    buttonsLayout->addWidget(likesButton);

    addWidget(telegramLabel);
    addWidget(telegramTable);
    addWidget(operationsLabel);
    addLayout(buttonsLayout);
}