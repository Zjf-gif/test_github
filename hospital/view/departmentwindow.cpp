#include "view/departmentwindow.h"
#include "ui_departmentwindow.h"

#include "common/appstyle.h"
#include "common/tableutils.h"
#include "viewmodel/departmentviewmodel.h"
#include "viewmodel/departmenttablemodel.h"
#include "view/departmenteditdialog.h"

#include <QMessageBox>

DepartmentWindow::DepartmentWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DepartmentWindow)
    , m_viewModel(new DepartmentViewModel(this))
{
    ui->setupUi(this);

    setFixedSize(820, 560);
    setWindowTitle(QStringLiteral("科室管理"));

    // 去掉标题栏右上角的“?”上下文帮助按钮，保留关闭按钮
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    setupUiStyle();

    ui->departmentTableView->setModel(m_viewModel->tableModel());
    TableUtils::applyStyle(ui->departmentTableView, QStringLiteral("暂无科室数据"));

    connect(ui->backButton, &QPushButton::clicked, this, &DepartmentWindow::onBackClicked);
    connect(ui->searchButton, &QPushButton::clicked, this, &DepartmentWindow::onSearchClicked);
    connect(ui->addButton, &QPushButton::clicked, this, &DepartmentWindow::onAddClicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &DepartmentWindow::onDeleteClicked);
    connect(ui->modifyButton, &QPushButton::clicked, this, &DepartmentWindow::onModifyClicked);
    connect(ui->searchEdit, &QLineEdit::returnPressed, this, &DepartmentWindow::onSearchClicked);

    // Tab 跳转顺序：搜索框 → 查找 → 添加 → 删除 → 修改 → 表格
    setTabOrder(ui->searchEdit, ui->searchButton);
    setTabOrder(ui->searchButton, ui->addButton);
    setTabOrder(ui->addButton, ui->deleteButton);
    setTabOrder(ui->deleteButton, ui->modifyButton);
    setTabOrder(ui->modifyButton, ui->departmentTableView);

    if (!m_viewModel->loadAll()) {
        showWarning(QStringLiteral("加载失败"), m_viewModel->lastError());
    }
    TableUtils::resizeColumnsToContents(ui->departmentTableView);
    refreshStatus();
}

DepartmentWindow::~DepartmentWindow()
{
    delete ui;
}

void DepartmentWindow::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));
    ui->backButton->setStyleSheet(AppStyle::backButtonStyle());
    ui->deleteButton->setStyleSheet(AppStyle::dangerButtonStyle());
    ui->statusLabel->setStyleSheet(QStringLiteral(
        "QLabel { color: #8A9099; font-size: 12px; background-color: transparent; }"));
}

void DepartmentWindow::refreshStatus()
{
    ui->statusLabel->setText(QStringLiteral("共 %1 条记录")
                                 .arg(m_viewModel->tableModel()->rowCount()));
}

int DepartmentWindow::currentSelectedRow() const
{
    const QModelIndexList list = ui->departmentTableView->selectionModel()->selectedRows();
    if (list.isEmpty()) {
        return -1;
    }
    return list.first().row();
}

void DepartmentWindow::onBackClicked()
{
    close();
}

void DepartmentWindow::onSearchClicked()
{
    if (!m_viewModel->search(ui->searchEdit->text())) {
        showWarning(QStringLiteral("查找失败"), m_viewModel->lastError());
        return;
    }
    TableUtils::resizeColumnsToContents(ui->departmentTableView);
    refreshStatus();
}

void DepartmentWindow::onAddClicked()
{
    DepartmentEditDialog dialog(DepartmentEditDialog::AddMode, this);
    if (dialog.exec() == QDialog::Accepted) {
        TableUtils::resizeColumnsToContents(ui->departmentTableView);
        refreshStatus();
    }
}

void DepartmentWindow::onModifyClicked()
{
    const int row = currentSelectedRow();
    if (row < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("请先在表格中选中要修改的科室"));
        return;
    }

    const int id = m_viewModel->tableModel()->idAt(row);
    if (id < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("未获取到有效的科室记录"));
        return;
    }

    DepartmentEditDialog dialog(DepartmentEditDialog::EditMode, this);
    dialog.setDepartmentId(id);
    if (dialog.exec() == QDialog::Accepted) {
        TableUtils::resizeColumnsToContents(ui->departmentTableView);
        refreshStatus();
    }
}

void DepartmentWindow::onDeleteClicked()
{
    const int row = currentSelectedRow();
    if (row < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("请先在表格中选中要删除的科室"));
        return;
    }

    const int id = m_viewModel->tableModel()->idAt(row);
    const QString name = m_viewModel->tableModel()->departmentAt(row).deptName;

    QMessageBox box(QMessageBox::Question, QStringLiteral("删除确认"),
                    QStringLiteral("确定要删除科室「%1」吗？删除后不可恢复。").arg(name),
                    QMessageBox::Yes | QMessageBox::No, this);
    box.setButtonText(QMessageBox::Yes, QStringLiteral("确定删除"));
    box.setButtonText(QMessageBox::No, QStringLiteral("取消"));
    if (box.exec() != QMessageBox::Yes) {
        return;
    }

    QString err;
    if (!m_viewModel->deleteDepartment(id, &err)) {
        showWarning(QStringLiteral("删除失败"), err);
        return;
    }

    refreshStatus();
    showInfo(QStringLiteral("提示"), QStringLiteral("删除成功"));
}

void DepartmentWindow::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}

void DepartmentWindow::showInfo(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Information, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}
