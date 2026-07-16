#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "mysql.h"
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    _mysql =  mysql::get_mysql_db();
    if(_mysql==nullptr)
    {
        qDebug()<<"_mysql初始化失败____mainWindow.cpp";
    }
    ui->stackedWidget->setCurrentIndex(0);
    // 左侧导航树宽度限制
     // 锁定左侧树最小最大宽度
    ui->treeWidget->setMinimumWidth(200);
    ui->treeWidget->setMaximumWidth(300);
    ui->treeWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->treeWidget->setSelectionMode(QAbstractItemView::SingleSelection);
  ui->treeWidget->setIndentation(18);
    initTreeMenu();
    connect(ui->treeWidget, &QTreeWidget::itemClicked,
            this, &MainWindow::onTreeItemClicked);
    this->resize(1550, 900);
}

void MainWindow::initTreeMenu()
{
    ui->treeWidget->clear();
    // 开启整行选中导航树
    ui->treeWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->treeWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    // 一级分类：会员管理
    QTreeWidgetItem* rootMember = new QTreeWidgetItem(ui->treeWidget);
    rootMember->setText(0, "会员管理");
    rootMember->setData(0, Qt::UserRole, "root_member");

    // 一级分类：数据视图
    QTreeWidgetItem* rootView = new QTreeWidgetItem(ui->treeWidget);
    rootView->setText(0, "数据视图");
    rootView->setData(0, Qt::UserRole, "root_view");

    // 默认全部展开
    rootMember->setExpanded(true);
    rootView->setExpanded(true);
}

void MainWindow::onTreeItemClicked(QTreeWidgetItem *item)
{
    QString routeTag = item->data(0, Qt::UserRole).toString();

    // 一级根分类root_ 开头，仅折叠菜单，不跳转页面
    if (routeTag.startsWith("root_"))
    {
        item->setExpanded(!item->isExpanded());
        return;
    }

    // 无合法路由直接返回
    if (routeTag.isEmpty())
    {
        qDebug() << "无绑定路由，无法跳转";
        return;
    }

    basic_page* targetPage = getOrCreatePage(routeTag);
    if (targetPage)
    {
        ui->stackedWidget->setCurrentWidget(targetPage);
        targetPage->onPageShow();
    }
}

// 对外开放注册接口，所有业务页面唯一注册入口
void MainWindow::Register_mainW_treeItem(QTreeWidgetItem* parentNode,
                                         const QString& menuText,
                                         const QString& routeId,
                                         std::function<basic_page*(QWidget*)> pageCreator)
{
    QTreeWidgetItem* subItem = new QTreeWidgetItem(parentNode);
    subItem->setText(0, menuText);
    subItem->setData(0, Qt::UserRole, routeId);
    m_factoryMap[routeId] = pageCreator;
}

QTreeWidget* MainWindow::getTreeWidget()
{
    return ui->treeWidget;
}

// 页面懒加载工厂，单例缓存，只创建一次
basic_page* MainWindow::getOrCreatePage(const QString &routeId)
{
    // 命中缓存直接复用
    if (m_pageMap.contains(routeId))
    {
        return m_pageMap[routeId];
    }
    // 路由未注册
    if (!m_factoryMap.contains(routeId))
    {
        qDebug() << "路由" << routeId << "未注册";
        return nullptr;
    }
    // 调用工厂生成页面，父对象为主窗口
    basic_page* pageIns = m_factoryMap[routeId](this);
    ui->stackedWidget->addWidget(pageIns);
    m_pageMap[routeId] = pageIns;
    return pageIns;
}

MainWindow::~MainWindow()
{
    delete ui;
    delete _mysql;
    m_pageMap.clear();
    m_factoryMap.clear();
}