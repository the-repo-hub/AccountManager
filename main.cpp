#include <QApplication>
#include <QTabWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QWidget>
#include <QLabel>
#include <QMainWindow>
#include <Qt>
#include <QPushButton>
#include <QWindow>
#include <QHeaderView>
#include <QGridLayout>

class InstagramUserTable : public QTableWidget {

public:
    explicit InstagramUserTable(int r=0, int c=6) : QTableWidget(r, c){
        setHorizontalHeaderLabels({"Full name", "Username", "Posts", "Subscribers", "Segment", "Last access"});
        horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
};

class ProxiesTable : public QTableWidget {
public:
    explicit ProxiesTable(int r=0, int c=4) : QTableWidget(r,c) {
        setHorizontalHeaderLabels({"IP", "Status", "Protocol", "Time (ms)"});
        horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }

};

class TasksTable : public QTableWidget {
public:
    TasksTable(int r=0, int c=4) : QTableWidget(r,c) {
        setHorizontalHeaderLabels({"Task", "Status", "Time estimated", "Percentage"});
        horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
};

class InstagramSubscribersWindow : public QWindow {

};

class InstagramOperationsWidget : public QWidget {

public:
    InstagramOperationsWidget() : QWidget() {
        auto operationsLayout = new QVBoxLayout;
        auto operationsLabel = new QLabel("Operations sector");
        auto buttonsLayout = new QGridLayout;
        operationsLayout->addWidget(operationsLabel);
        operationsLayout->addLayout(buttonsLayout);
        auto subscribeButton = new QPushButton("Subscribers");
        auto likesButton = new QPushButton("Likes");
        buttonsLayout->addWidget(subscribeButton);
        buttonsLayout->addWidget(likesButton);
        setLayout(operationsLayout);
    }
};

class MainTabWidget : public QTabWidget {

public:
    explicit MainTabWidget() : QTabWidget() {
        //insta users tab
        auto *usersLabel = new QLabel("Users table");
        auto *instaTable = new InstagramUserTable;
        auto *usersLayout = new QVBoxLayout;
        usersLayout->addWidget(usersLabel);
        usersLayout->addWidget(instaTable);
        auto instagramOperationsWidget = new InstagramOperationsWidget;
        usersLayout->addWidget(instagramOperationsWidget);
        auto *usersTab = new QWidget;
        usersTab->setLayout(usersLayout);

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
        auto tasksTab = new QWidget;
        tasksTab->setLayout(tasksLayout);

        //proxies tab
        auto proxiesLabel = new QLabel("Proxies table");
        auto proxiesTable = new ProxiesTable;
        auto proxiesLayout = new QVBoxLayout;
        proxiesLayout->addWidget(proxiesLabel);
        proxiesLayout->addWidget(proxiesTable);
        auto proxiesTab = new QWidget;
        proxiesTab->setLayout(proxiesLayout);

        //add tabs
        addTab(usersTab, "Users");
        addTab(proxiesTab, "Proxies");
        addTab(tasksTab, "Tasks");
    }
};

class ServicesWidget : public QWidget {

public:
    explicit ServicesWidget() : QWidget() {
        auto sidePanelLayout = new QVBoxLayout;
        auto nameLabel = new QLabel("Services");
        nameLabel->setAlignment(Qt::AlignCenter);
        sidePanelLayout->addWidget(nameLabel);

        auto buttonsLayout = new QVBoxLayout;
        auto instagramButton = new QPushButton("Instagram");
        buttonsLayout->addWidget(instagramButton);
        auto telegramButton = new QPushButton("Telegram");
        buttonsLayout->addWidget(telegramButton);

        auto *buttonsWidget = new QWidget;
        buttonsWidget->setLayout(buttonsLayout);
        sidePanelLayout->addWidget(buttonsWidget, 10);
        setLayout(sidePanelLayout);
    }
};

class MainWindow : public QMainWindow {

public:
    MainWindow() : QMainWindow() {
        setGeometry(100,100,800,400);
        auto *tabWidget = new MainTabWidget;
        auto *panelWidget = new ServicesWidget;
        auto *mainLayout = new QHBoxLayout;
        mainLayout->addWidget(panelWidget, 1);
        mainLayout->addWidget(tabWidget, 5);
        auto *centralWidget = new QWidget;
        centralWidget->setLayout(mainLayout);
        setCentralWidget(centralWidget);
    }

};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return QApplication::exec();
}
