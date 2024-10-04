#include <QApplication>
#include "instagram.h"

class MainWindow : public QMainWindow {
public:
    InstagramTabsWidget *instagramTabsWidget = new InstagramTabsWidget;
    TabsWidgetAll *tabsWidgetAll = new TabsWidgetAll;
    MainWindow() : QMainWindow() {
        setGeometry(100,100,800,400);
        auto *servicesPanelLayout = new ServicesLayout(this);
        auto *mainLayout = new QHBoxLayout;
        mainLayout->addLayout(servicesPanelLayout, 1);
        mainLayout->addWidget(instagramTabsWidget, 5);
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
