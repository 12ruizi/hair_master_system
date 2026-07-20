#include "homepage.h"
#include "ui_homepage.h"
#include <QTimer>
#include "mainwindow.h"
homePage::homePage(QWidget *parent)
    : basic_page(parent)
    , ui(new Ui::homePage)
{
    ui->setupUi(this);
}

homePage::~homePage()
{
    delete ui;
}

__attribute__((used))
struct RegisterHomepage
{
    RegisterHomepage()
    {
        QTimer::singleShot(0, [](){
            QList<QWidget*> topWin = qApp->topLevelWidgets();
            MainWindow* mainWin = nullptr;
            for(auto w : topWin)
            {
                mainWin = qobject_cast<MainWindow*>(w);
                if(mainWin) break;
            }
            if(!mainWin) return;
            mainWin->Register_mainW_treeItem(
                nullptr,
                "首页",
                "route_homePage",
                [](QWidget* p)->basic_page*{
                    return new homePage(p);
                }
                );
        });
    }
} g_autoRegHomePage;
