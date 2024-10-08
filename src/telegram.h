//
// Created by debian on 10/4/24.
//

#ifndef ACCOUNTMANAGER_TELEGRAM_H
#define ACCOUNTMANAGER_TELEGRAM_H
#include "base.h"

class TelegramTabsWidget : public TabWidgetBase {
    QWidget *mainWindow{nullptr};
public:
    explicit TelegramTabsWidget(QWidget *m);
};

class TelegramUsersTabLayout : public QVBoxLayout {
public:
    TelegramUsersTabLayout();
};

class TelegramUsersTable : public QTableWidget{
public:
    explicit TelegramUsersTable(int r, int c);
};
#endif //ACCOUNTMANAGER_TELEGRAM_H
