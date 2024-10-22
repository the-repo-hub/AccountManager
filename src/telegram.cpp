#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <QGridLayout>
#include "telegram.h"
#include "main.h"

TelegramTabsWidget::TelegramTabsWidget(MainWindow *m) : mainWindow(m), TabWidgetBase() {
    auto *telegramLabel = new QLabel("Users table");
    auto *telegramTable = new TelegramUsersTable(0,5);
    auto *operationsLabel = new QLabel("Operations sector");
    auto *subscribeButton = new QPushButton("Subscribers");
    auto *likesButton = new QPushButton("Likes");

    auto *buttonsLayout = new QGridLayout;
    buttonsLayout->addWidget(subscribeButton);
    buttonsLayout->addWidget(likesButton);

    auto *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(telegramLabel);
    mainLayout->addWidget(telegramTable);
    mainLayout->addWidget(operationsLabel);
    mainLayout->addLayout(buttonsLayout);
    auto *telegramWidget = new QWidget;
    telegramWidget->setLayout(mainLayout);
    addTab(telegramWidget, "Users");
    addTab(proxiesTab, "Proxies");
    addTab(tasksTab, "Tasks");
}

TelegramUsersTable::TelegramUsersTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"Full name", "Username", "Subscribers", "Segment", "Last access"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}
