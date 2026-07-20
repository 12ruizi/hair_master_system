#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QStackedWidget>
#include <QTreeWidget>
#include <QMap>
#include "basic_page.h"
#include "mysql.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE
using PageFactory = std::function<basic_page*(QWidget*)>;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
     QTreeWidget* getTreeWidget();
    void  Register_mainW_treeItem(QTreeWidgetItem* parentNode,
                                 const QString& menuText,
                                 const QString& routeId,
                                 std::function<basic_page*(QWidget*)> pageCreator);
private:
    basic_page* getOrCreatePage(const QString &pageName);
    void initTreeMenu();


private slots:
    void onTreeItemClicked(QTreeWidgetItem *item);

private:
    Ui::MainWindow *ui;
    mysql * _mysql;
    QStackedWidget *_stackedWiget;
    QMap<QString, PageFactory> m_factoryMap;
    QMap<QString, basic_page*> m_pageMap;//懒加载模式，刚开始的时候需要哪个创建哪一个让后放入map里面，避程序启动慢。那会不会存在后期页面很多然后就创建了很多页面指针导致运行速度慢呢？
};
#endif // MAINWINDOW_H
