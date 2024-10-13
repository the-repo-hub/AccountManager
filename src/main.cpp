#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QObject>
#include <QWidget>
#include <QMainWindow>
#include "instagram.h"
#include "telegram.h"
#include "database.h"

class MainWindow : public QMainWindow {
public:
    QWidget *servicesWidget{nullptr};
    TabWidgetBase *currentTabsWidget{nullptr};
    QWidget *centralWidget{nullptr};
    DataBase* base;
    explicit MainWindow(DataBase* base);
    void closeEvent(QCloseEvent *event) override;
};

class ServicesWidget : public QWidget {
    MainWindow* mainWindow{nullptr};
public:
    explicit ServicesWidget(MainWindow* m);
public slots:
    void instagram_replace_widget();
    void telegram_replace_widget();
};

MainWindow::MainWindow(DataBase* base) : base(base), QMainWindow() {
    auto mainLayout = new QHBoxLayout;
    currentTabsWidget = new InstagramTabsWidget(this);
    servicesWidget = new ServicesWidget(this);
    mainLayout->addWidget(servicesWidget);
    mainLayout->addWidget(currentTabsWidget);
    centralWidget = new QWidget;
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);
}

void MainWindow::closeEvent(QCloseEvent *event) {
    base->close();
    QMainWindow::closeEvent(event);
}

ServicesWidget::ServicesWidget(MainWindow* m) : mainWindow(m), QWidget() {
    auto *nameLabel = new QLabel("Services");
    nameLabel->setAlignment(Qt::AlignCenter);
    auto *middleLayout = new QVBoxLayout;
    auto *instagramButton = new QPushButton("Instagram");
    instagramButton->setMinimumHeight(50);
    instagramButton->setMinimumWidth(150);
    connect(instagramButton, &QPushButton::clicked, this, &ServicesWidget::instagram_replace_widget);
    middleLayout->addWidget(instagramButton);
    auto *telegramButton = new QPushButton("Telegram");
    telegramButton->setMinimumHeight(50);
    connect(telegramButton, &QPushButton::clicked, this, &ServicesWidget::telegram_replace_widget);
    middleLayout->addWidget(telegramButton);
    auto *allServicesButton = new QPushButton("All services");
    allServicesButton->setMinimumHeight(50);
    auto *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(nameLabel,1);
    mainLayout->addLayout(middleLayout);
    mainLayout->addWidget(new QLabel);
    mainLayout->addWidget(allServicesButton);
    mainLayout->addWidget(new QLabel, 10);
    setLayout(mainLayout);
}

void ServicesWidget::instagram_replace_widget() {
    mainWindow->centralWidget->layout()->removeWidget(mainWindow->currentTabsWidget);
    mainWindow->currentTabsWidget = new InstagramTabsWidget(mainWindow);
    mainWindow->centralWidget->layout()->addWidget(mainWindow->currentTabsWidget);
}

void ServicesWidget::telegram_replace_widget() {
    mainWindow->centralWidget->layout()->removeWidget(mainWindow->currentTabsWidget);
    mainWindow->currentTabsWidget = new TelegramTabsWidget(mainWindow);
    mainWindow->centralWidget->layout()->addWidget(mainWindow->currentTabsWidget);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    auto *base = new DataBase;
    MainWindow window(base);
    window.show();
    return QApplication::exec();
}
