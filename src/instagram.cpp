#include "instagram.h"
#include <QHeaderView>
#include <QWidget>
#include <QLabel>
#include <QPushButton>

InstagramUserTable::InstagramUserTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"Full name", "Username", "Posts", "Subscribers", "Segment", "Last access"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}


InstagramUsersTabLayout::InstagramUsersTabLayout() : QVBoxLayout() {
    auto *instagramLabel = new QLabel("Users table");
    auto *instagramTable = new InstagramUserTable(0,6);
    auto *operationsLabel = new QLabel("Operations sector");
    auto *subscribeButton = new QPushButton("Subscribers");
    auto *likesButton = new QPushButton("Likes");

    auto *buttonsLayout = new QGridLayout;
    buttonsLayout->addWidget(subscribeButton);
    buttonsLayout->addWidget(likesButton);

    addWidget(instagramLabel);
    addWidget(instagramTable);
    addWidget(operationsLabel);
    addLayout(buttonsLayout);
}

InstagramTabsWidget::InstagramTabsWidget() : TabWidgetBase() {
    auto *instagramUsersLayout = new InstagramUsersTabLayout;
    auto *instagramWidget = new QWidget;
    instagramWidget->setLayout(instagramUsersLayout);
    addTab(instagramWidget, "Users");
    addTab(proxiesTab, "Proxies");
    addTab(tasksTab, "Tasks");
}
