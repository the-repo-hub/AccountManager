#include <QApplication>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QWidget>
#include <QLabel>
#include <QMainWindow>
#include <QHBoxLayout>
#include <QListWidget>
#include <Qt>

class InstagramUserTable : public QTableWidget {

public:
    explicit InstagramUserTable(int r=0, int c=5) : QTableWidget(r, c){
        setHorizontalHeaderLabels({"Full name", "Username", "Posts", "Subscribers", "Last access"});
    }
};

class ProxiesTable : public QTableWidget {
public:
    explicit ProxiesTable(int r=0, int c=3) : QTableWidget(r,c) {
        setHorizontalHeaderLabels({"IP", "Status", "Time (ms)"});
    }

};

class MainTabWidget : public QTabWidget {
    QWidget *users;
    QWidget *proxies;
    QVBoxLayout *usersLayout;
    QVBoxLayout *proxiesLayout;
    QLabel *usersLabel;
    QLabel *proxiesLabel;
    InstagramUserTable *instaTable;
    ProxiesTable *proxiesTable;

public:
    explicit MainTabWidget() : QTabWidget() {

        //users
        usersLabel = new QLabel("Users table");
        instaTable = new InstagramUserTable;
        usersLayout = new QVBoxLayout;
        usersLayout->addWidget(usersLabel);
        usersLayout->addWidget(instaTable);
        users = new QWidget;
        users->setLayout(usersLayout);

        //proxies
        proxiesLabel = new QLabel("Proxies table");
        proxiesTable = new ProxiesTable;
        proxiesLayout = new QVBoxLayout;
        proxiesLayout->addWidget(proxiesLabel);
        proxiesLayout->addWidget(proxiesTable);
        proxies = new QWidget;
        proxies->setLayout(proxiesLayout);

        addTab(users, "Users");
        addTab(proxies, "Proxies");
    }
};

class SidePanelWidget : public QWidget {
    QLabel *nameLabel;
    QListWidget *list;
    QVBoxLayout *sidePanelLayout;
public:
    explicit SidePanelWidget() : QWidget() {
        nameLabel = new QLabel("Services");
        nameLabel->setAlignment(Qt::AlignCenter);
        list = new QListWidget;
        sidePanelLayout = new QVBoxLayout;
        sidePanelLayout->addWidget(nameLabel,1);
        sidePanelLayout->addWidget(list,20);
        setLayout(sidePanelLayout);
    }
};

class MainWindow : public QMainWindow {

public:
    MainWindow() : QMainWindow() {
        setGeometry(100,100,800,400);
        MainTabWidget *tabWidget = new MainTabWidget;
        SidePanelWidget *panelWidget = new SidePanelWidget;
        QHBoxLayout *mainLayout = new QHBoxLayout;
        mainLayout->addWidget(panelWidget, 1);
        mainLayout->addWidget(tabWidget, 3);
        QWidget *centralWidget = new QWidget;
        centralWidget->setLayout(mainLayout);
        setCentralWidget(centralWidget);
    }

};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();
    return app.exec();
}
