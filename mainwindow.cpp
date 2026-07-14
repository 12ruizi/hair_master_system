#include "mainwindow.h"
#include "cur_card.h"
#include "ui_mainwindow.h"
#include "mysql.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //初始话数据库连接
    _mysql =new mysql(this);
    //初始化视图

    ui->stackedWidget->setCurrentIndex(0);
    initTreeMenu();
    if(ui->treeWidget->topLevelItemCount() > 0) {
        // 获取第 0 个顶层节点（即“会员管理”）
        QTreeWidgetItem *firstItem = ui->treeWidget->topLevelItem(0);
        // 设置为当前选中项（视觉上高亮）
        ui->treeWidget->setCurrentItem(firstItem);
        // 手动调用一次点击逻辑，确保右侧页面被加载并显示
        onTreeItemClicked(firstItem);
    }

        m_factoryMap["cur_card"] = [](QWidget *parent) -> basic_page* {
            return new cur_card(parent);
        };

    connect(ui->treeWidget, &QTreeWidget::itemClicked,
            this, &MainWindow::onTreeItemClicked);
}
void MainWindow::initTreeMenu()
{
    ui->treeWidget->clear();
    QTreeWidgetItem * cardItem =new QTreeWidgetItem(ui->treeWidget);
    cardItem->setText(0,"卡");
    QTreeWidgetItem * Cur_CardItem =new QTreeWidgetItem(cardItem);
    Cur_CardItem->setText(0,"CUR");
    Cur_CardItem->setData(0,Qt::UserRole,"cur_card");
    QTreeWidgetItem * VIPCardItem =new QTreeWidgetItem(cardItem);
    VIPCardItem->setText(0,"VIP");
    VIPCardItem->setData(0,Qt::UserRole,"VIP_card");

    QTreeWidgetItem *viewItem = new QTreeWidgetItem(ui->treeWidget);
    viewItem->setText(0,"视图");
    viewItem->setData(0,Qt::UserRole,"view");//绑定索引1
}
void MainWindow::onTreeItemClicked(QTreeWidgetItem *item)
{
    QString pageId = item->data(0, Qt::UserRole).toString();
    if (pageId.isEmpty()) return;

    basic_page *page = getOrCreatePage(pageId);

    // 3. 切换显示
    if (page) {
        ui->stackedWidget->setCurrentWidget(page);
        page->onPageShow();
    }
}

basic_page* MainWindow::getOrCreatePage(const QString &pageName)
{

    if (m_pageMap.contains(pageName)) {
        return m_pageMap[pageName];
    }

    // 如果没有创建过，检查工厂里有没有这个页面
    if (m_factoryMap.contains(pageName)) {
        // 直接调用那个绑定的 lambda 函数来创建对象
        basic_page *newPage = m_factoryMap[pageName](this);
        ui->stackedWidget->addWidget(newPage);
        m_pageMap[pageName] = newPage;
        return newPage;
    }

    return nullptr; // 找不到页面
}




MainWindow::~MainWindow()
{
    delete ui;
    delete _mysql;
     m_pageMap.clear();
}


