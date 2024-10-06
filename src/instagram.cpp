#include "instagram.h"
#include <QHeaderView>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QSpinBox>

InstagramUserTable::InstagramUserTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"Full name", "Username", "Posts", "Subscribers", "Segment", "Last access"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}


InstagramUsersTabLayout::InstagramUsersTabLayout() : QVBoxLayout() {
    auto *instagramLabel = new QLabel("Users table");
    auto *instagramTable = new InstagramUserTable(0,6);
    auto *operationsLabel = new QLabel("Operations sector");
    auto *subscribeButton = new QPushButton("Subscribers");
    subscribeButton->setMinimumHeight(50);
    subscribeButton->setMinimumWidth(150);
    connect(subscribeButton, &QPushButton::clicked, this, &InstagramUsersTabLayout::subscribers_button_action);
    auto *likesButton = new QPushButton("Likes");
    likesButton->setMinimumHeight(50);
    likesButton->setMinimumWidth(150);

    auto *buttonsLayout = new QGridLayout;
    buttonsLayout->addWidget(subscribeButton);
    buttonsLayout->addWidget(likesButton);

    addWidget(instagramLabel);
    addWidget(instagramTable);
    addWidget(operationsLabel);
    addLayout(buttonsLayout);
}
void InstagramUsersTabLayout::subscribers_button_action() {
    auto *s = new InstagramSubscribersWindow;
    s->show();
}
InstagramSubscribersWindow::InstagramSubscribersWindow() : QWidget() {
    auto *usernamesLabel = new QLabel("Put the usernames, which needed to be subscribed");
    auto *textArea = new QTextEdit;
    auto *countLabel = new QLabel("Subscribers count");
    auto *countSpinBox = new QSpinBox;
    auto *startButton = new QPushButton("Add tasks");
    auto *cancelButton = new QPushButton("Cancel");
    connect(cancelButton, &QPushButton::clicked, this, &InstagramSubscribersWindow::close);
    auto *mainLayout = new QHBoxLayout;
    auto *leftLayout = new QVBoxLayout;
    auto *rightLayout = new QVBoxLayout;
    leftLayout->addWidget(usernamesLabel);
    leftLayout->addWidget(textArea);
    rightLayout->addWidget(countLabel);
    rightLayout->addWidget(countSpinBox);
    rightLayout->addWidget(startButton);
    rightLayout->addWidget(cancelButton);
    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);
    setLayout(mainLayout);
}


InstagramTabsWidget::InstagramTabsWidget() : TabWidgetBase() {
    auto *instagramUsersLayout = new InstagramUsersTabLayout;
    auto *instagramWidget = new QWidget;
    instagramWidget->setLayout(instagramUsersLayout);
    addTab(instagramWidget, "Users");
    addTab(proxiesTab, "Proxies");
    addTab(tasksTab, "Tasks");
}
