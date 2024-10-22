//
// Created by debian on 10/4/24.
//

#ifndef ACCOUNTMANAGER_TELEGRAM_H
#define ACCOUNTMANAGER_TELEGRAM_H
#include "baseclasses.h"
#include "main.h"

class TelegramTabsWidget : public TabWidgetBase {
    MainWindow *mainWindow{nullptr};
public:
    explicit TelegramTabsWidget(MainWindow *m);
};

class TelegramUsersTable : public QTableWidget{
public:
    explicit TelegramUsersTable(int r, int c);
};
#endif //ACCOUNTMANAGER_TELEGRAM_H
