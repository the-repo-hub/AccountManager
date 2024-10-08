#include <QHeaderView>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QSpinBox>
#include <QDialog>
#include <QCloseEvent>
#include "instagram.h"

InstagramUserTable::InstagramUserTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"Full name", "Username", "Posts", "Subscribers", "Segment", "Last access"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

InstagramTabsWidget::InstagramTabsWidget(QMainWindow* m) : mainWindow(m), TabWidgetBase() {
    auto *instagramLabel = new QLabel("Users table");
    auto *instagramTable = new InstagramUserTable(0,6);
    auto *operationsLabel = new QLabel("Operations sector");
    auto *subscribeButton = new QPushButton("Subscribers");
    subscribeButton->setMinimumHeight(50);
    subscribeButton->setMinimumWidth(150);
    connect(subscribeButton, &QPushButton::clicked, new InstagramSubscribersWindow(this), &InstagramSubscribersWindow::show);
    auto *likesButton = new QPushButton("Likes");
    likesButton->setMinimumHeight(50);
    likesButton->setMinimumWidth(150);
    auto *addUsersButton = new QPushButton("Add users");
    addUsersButton->setMinimumHeight(50);
    addUsersButton->setMinimumWidth(150);
    connect(addUsersButton, &QPushButton::clicked, new InstagramAddUsersWindow(this), &InstagramAddUsersWindow::show);
    auto *buttonsLayout = new QGridLayout;
    buttonsLayout->addWidget(subscribeButton);
    buttonsLayout->addWidget(likesButton);
    buttonsLayout->addWidget(addUsersButton);
    auto mainLayout = new QVBoxLayout;
    mainLayout->addWidget(instagramLabel);
    mainLayout->addWidget(instagramTable);
    mainLayout->addWidget(operationsLabel);
    mainLayout->addLayout(buttonsLayout);
    auto *instagramWidget = new QWidget;
    instagramWidget->setLayout(mainLayout);
    addTab(instagramWidget, "Users");
    addTab(proxiesTab, "Proxies");
    addTab(tasksTab, "Tasks");
}

InstagramSubscribersWindow::InstagramSubscribersWindow(InstagramTabsWidget *t) : tabsWidget(t), QDialog() {
    auto *usernamesLabel = new QLabel("Put the usernames, which needed to be subscribed");
    auto *textArea = new QTextEdit;
    auto *countLabel = new QLabel("Subscribers count");
    auto *countSpinBox = new QSpinBox;
    countSpinBox->setMinimum(1);
    countSpinBox->setDisplayIntegerBase(10);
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

void InstagramSubscribersWindow::closeEvent(QCloseEvent *cls) {
    tabsWidget->mainWindow->setEnabled(true);
    QDialog::closeEvent(cls);
}

void InstagramSubscribersWindow::showEvent(QShowEvent *cls) {
    tabsWidget->mainWindow->setEnabled(false);
    QDialog::showEvent(cls);
}


InstagramAddUsersWindow::InstagramAddUsersWindow(InstagramTabsWidget *t) : tabsWidget(t), QDialog() {
    auto *usernamesLabel = new QLabel("List of the usernames, needed to be created");
    auto *textArea = new QTextEdit;
    auto *startButton = new QPushButton("Add tasks");
    auto *cancelButton = new QPushButton("Cancel");
    connect(cancelButton, &QPushButton::clicked, this, &InstagramAddUsersWindow::close);
    auto *mainLayout = new QHBoxLayout;
    auto *leftLayout = new QVBoxLayout;
    auto *rightLayout = new QVBoxLayout;
    leftLayout->addWidget(usernamesLabel);
    leftLayout->addWidget(textArea);
    rightLayout->addWidget(startButton);
    rightLayout->addWidget(cancelButton);
    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);
    setLayout(mainLayout);
}

void InstagramAddUsersWindow::closeEvent(QCloseEvent *cls) {
    tabsWidget->mainWindow->setEnabled(true);
    QDialog::closeEvent(cls);
}

void InstagramAddUsersWindow::showEvent(QShowEvent *cls) {
    tabsWidget->mainWindow->setEnabled(false);
    QDialog::showEvent(cls);
}