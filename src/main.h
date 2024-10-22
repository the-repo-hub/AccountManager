#ifndef ACCOUNTMANAGER_MAIN_H
#define ACCOUNTMANAGER_MAIN_H
#include <QMainWindow>
#include <QWidget>
#include "baseclasses.h"
#include "database.h"

class MainWindow : public QMainWindow {
public:
    QWidget *servicesWidget{nullptr};
    TabWidgetBase *currentTabsWidget{nullptr};
    QWidget *centralWidget{nullptr};
    DataBase* base{nullptr};
    MainWindow();
    void closeEvent(QCloseEvent *event) override;
};

class ServicesWidget : public QWidget {
    MainWindow* mainWindow{nullptr};
public:
    explicit ServicesWidget(MainWindow* m);
    void instagram_replace_widget();
    void telegram_replace_widget();
};
#endif //ACCOUNTMANAGER_MAIN_H
