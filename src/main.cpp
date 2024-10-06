#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QObject>
#include <QWidget>
#include "instagram.h"
#include "telegram.h"

class MainWindow : public QWidget {
public:
    QHBoxLayout *mainLayout{nullptr};
    TabWidgetBase* currentTabsWidget{nullptr};
    MainWindow();
};

class ServicesLayout : public QVBoxLayout {
    MainWindow* mainWindow{nullptr};
public:
    explicit ServicesLayout(MainWindow* m);
public slots:
    void instagram_replace_widget();
    void telegram_replace_widget();
};

MainWindow::MainWindow() : QWidget() {
    mainLayout = new QHBoxLayout;
    currentTabsWidget = new InstagramTabsWidget;
    setGeometry(100,100,800,400);
    auto *servicesPanelLayout = new ServicesLayout(this);
    mainLayout->addLayout(servicesPanelLayout);
    mainLayout->addWidget(currentTabsWidget);
    setLayout(mainLayout);
}

ServicesLayout::ServicesLayout(MainWindow* m) : mainWindow(m), QVBoxLayout() {
    auto *nameLabel = new QLabel("Services");
    nameLabel->setAlignment(Qt::AlignCenter);
    auto *middleLayout = new QVBoxLayout;
    auto *instagramButton = new QPushButton("Instagram");
    instagramButton->setMinimumHeight(50);
    instagramButton->setMinimumWidth(150);
    connect(instagramButton, &QPushButton::clicked, this, &ServicesLayout::instagram_replace_widget);
    middleLayout->addWidget(instagramButton);
    auto *telegramButton = new QPushButton("Telegram");
    telegramButton->setMinimumHeight(50);
    connect(telegramButton, &QPushButton::clicked, this, &ServicesLayout::telegram_replace_widget);
    middleLayout->addWidget(telegramButton);
    auto *manageButton = new QPushButton("All services");
    manageButton->setMinimumHeight(50);
    addWidget(nameLabel, 1);
    addLayout(middleLayout);
    addWidget(new QLabel);
    addWidget(manageButton);
    addWidget(new QLabel, 10);
}

void ServicesLayout::instagram_replace_widget() {
    mainWindow->mainLayout->removeWidget(mainWindow->currentTabsWidget);
    mainWindow->currentTabsWidget = new InstagramTabsWidget;
    mainWindow->mainLayout->addWidget(mainWindow->currentTabsWidget);
}

void ServicesLayout::telegram_replace_widget() {
    mainWindow->mainLayout->removeWidget(mainWindow->currentTabsWidget);
    mainWindow->currentTabsWidget = new TelegramTabsWidget;
    mainWindow->mainLayout->addWidget(mainWindow->currentTabsWidget);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return QApplication::exec();
}
