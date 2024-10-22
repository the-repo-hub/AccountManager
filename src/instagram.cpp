#include <QHeaderView>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QSpinBox>
#include <QDialog>
#include <QCloseEvent>
#include <QString>
#include <QStringList>
#include <QTableWidgetItem>
#include <QGridLayout>
#include <utility>
#include "instagram.h"

InstagramUser::InstagramUser(
        std::string full_name, std::string username, int posts, int subscribers, std::string segment, std::string last_access
) : full_name(std::move(full_name)), username(std::move(username)), posts(posts), subscribers(subscribers), segment(std::move(segment)), last_access(std::move(last_access)) {
}

InstagramUserTable::InstagramUserTable(int r, int c) : QTableWidget(r, c) {
    setHorizontalHeaderLabels({"Full name", "Username", "Posts", "Subscribers", "Segment", "Last access"});
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

InstagramTabsWidget::InstagramTabsWidget(MainWindow* m) : mainWindow(m), TabWidgetBase() {
    auto *instagramLabel = new QLabel("Users table");
    auto *instagramTable = new InstagramUserTable(0,6);
    auto *operationsLabel = new QLabel("Operations sector");
    auto *subscribeButton = new QPushButton("Subscribers");
    subscribeButton->setMinimumHeight(50);
    connect(subscribeButton, &QPushButton::clicked, new InstagramSubscribersWindow(this), &InstagramSubscribersWindow::show);
    auto *likesButton = new QPushButton("Likes");
    likesButton->setMinimumHeight(50);
    auto *addUsersButton = new QPushButton("Add users");
    addUsersButton->setMinimumHeight(50);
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
    textArea = new QTextEdit;
    auto *setTasksButton = new QPushButton("Set");
    connect(setTasksButton, &QPushButton::clicked, this, &InstagramAddUsersWindow::set_button_action);
    tasksTable = new TasksTable;
    addTasksButton = new QPushButton("Add tasks");
    addTasksButton->setEnabled(false);
    connect(addTasksButton, &QPushButton::clicked, this, &InstagramAddUsersWindow::add_tasks_button_action);
    auto *cancelButton = new QPushButton("Cancel");
    connect(cancelButton, &QPushButton::clicked, this, &InstagramAddUsersWindow::close);
    auto *mainLayout = new QVBoxLayout;
    auto *upperLayout = new QHBoxLayout;
    mainLayout->addWidget(usernamesLabel);
    upperLayout->addWidget(textArea);
    upperLayout->addWidget(setTasksButton);
    mainLayout->addLayout(upperLayout);
    mainLayout->addWidget(tasksTable);
    mainLayout->addWidget(addTasksButton);
    mainLayout->addWidget(cancelButton);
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

void InstagramAddUsersWindow::set_button_action() {
    //todo: add regex
    tasksTable->clearContents();
    QString text = textArea->toPlainText();
    if (text.isEmpty()) {
        tasksTable->setRowCount(0);
        addTasksButton->setEnabled(false);
        return;
    }
    QStringList words = text.split("\n");
    taskBufferLength = words.length();
    tasksTable->setRowCount(taskBufferLength);
    tasksBuffer = new Task * [taskBufferLength];
    for (int i=0; i<taskBufferLength; i++) {
        qDebug() << words[i];
        Task *task = new Task(task_type::create, words[i].toStdString(), "", task_status::queued, task_section::instagram);
        tasksTable->setItem(i,0, new QTableWidgetItem(QString::fromStdString(task->type)));
        tasksTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(task->username)));
        tasksTable->setItem(i, 2, new QTableWidgetItem("None"));
        tasksTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(task->status)));
        tasksTable->setItem(i,4,new QTableWidgetItem(QString::fromStdString(task->section)));
        tasksBuffer[i] = task;
    }
    addTasksButton->setEnabled(true);
}

void InstagramAddUsersWindow::add_tasks_button_action() {
    tabsWidget->mainWindow->base->add_tasks(tasksBuffer, taskBufferLength);
    delete[] tasksBuffer;
    taskBufferLength=0;
    close();
}