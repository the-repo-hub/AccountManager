//
// Created by debian on 10/4/24.
//

#ifndef ACCOUNTMANAGER_INSTAGRAM_H
#define ACCOUNTMANAGER_INSTAGRAM_H

#endif //ACCOUNTMANAGER_INSTAGRAM_H
#include <QTableWidget>
#include <QWindow>
#include "base.h"

class InstagramUserTable : public QTableWidget{
public:
    explicit InstagramUserTable(int r, int c);
};

class InstagramSubscribersWindow : public QWindow{
public:
    explicit InstagramSubscribersWindow();
};


class InstagramUsersTabLayout : public QVBoxLayout {
public:
    InstagramUsersTabLayout();
};

class InstagramTabsWidget : public TabWidgetBase {
public:
    InstagramTabsWidget();
};