#include "view/patientwindow.h"
#include "ui_patientwindow.h"

#include "common/appstyle.h"
#include "common/tableutils.h"
#include "viewmodel/patientviewmodel.h"
#include "viewmodel/patienttablemodel.h"
#include "view/patienteditdialog.h"

#include <QMessageBox>

PatientWindow::PatientWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PatientWindow)
    , m_viewModel(new PatientViewModel(this))
{
    ui->setupUi(this);

    setFixedSize(900, 600);
    setWindowTitle(QStringLiteral("患者管理"));

    // 去掉标题栏右上角的“?”上下文帮助按钮，保留关闭按钮
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    setupUiStyle();

    // 表格绑定自定义 QAbstractTableModel
    ui->patientTableView->setModel(m_viewModel->tableModel());
    TableUtils::applyStyle(ui->patientTableView, QStringLiteral("暂无患者数据"));

    // Qt5 新式信号槽
    connect(ui->backButton, &QPushButton::clicked, this, &PatientWindow::onBackClicked);
    connect(ui->searchButton, &QPushButton::clicked, this, &PatientWindow::onSearchClicked);
    connect(ui->addButton, &QPushButton::clicked, this, &PatientWindow::onAddClicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &PatientWindow::onDeleteClicked);
    connect(ui->modifyButton, &QPushButton::clicked, this, &PatientWindow::onModifyClicked);

    // 搜索框回车即查找
    connect(ui->searchEdit, &QLineEdit::returnPressed, this, &PatientWindow::onSearchClicked);

    // Tab 跳转顺序：搜索框 → 查找 → 添加 → 删除 → 修改 → 表格
    setTabOrder(ui->searchEdit, ui->searchButton);
    setTabOrder(ui->searchButton, ui->addButton);
    setTabOrder(ui->addButton, ui->deleteButton);
    setTabOrder(ui->deleteButton, ui->modifyButton);
    setTabOrder(ui->modifyButton, ui->patientTableView);

    // 打开窗口自动加载全部患者数据
    if (!m_viewModel->loadAll()) {
        showWarning(QStringLiteral("加载失败"), m_viewModel->lastError());
    }
    TableUtils::resizeColumnsToContents(ui->patientTableView);
    refreshStatus();
}

PatientWindow::~PatientWindow()
{
    delete ui;
}

void PatientWindow::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));
    ui->backButton->setStyleSheet(AppStyle::backButtonStyle());
    ui->deleteButton->setStyleSheet(AppStyle::dangerButtonStyle());
    ui->statusLabel->setStyleSheet(QStringLiteral(
        "QLabel { color: #8A9099; font-size: 12px; background-color: transparent; }"));
}

void PatientWindow::refreshStatus()
{
    const int count = m_viewModel->tableModel()->rowCount();
    ui->statusLabel->setText(QStringLiteral("共 %1 条记录").arg(count));
}

int PatientWindow::currentSelectedRow() const
{
    const QModelIndexList list = ui->patientTableView->selectionModel()->selectedRows();
    if (list.isEmpty()) {
        return -1;
    }
    return list.first().row();
}

void PatientWindow::onBackClicked()
{
    // 安全关闭当前子窗口，回到上一级
    close();
}

void PatientWindow::onSearchClicked()
{
    const QString keyword = ui->searchEdit->text();
    if (!m_viewModel->search(keyword)) {
        showWarning(QStringLiteral("查找失败"), m_viewModel->lastError());
        return;
    }
    TableUtils::resizeColumnsToContents(ui->patientTableView);
    refreshStatus();
}

void PatientWindow::onAddClicked()
{
    PatientEditDialog dialog(PatientEditDialog::AddMode, this);
    // 模态对话框：保存成功才关闭
    if (dialog.exec() == QDialog::Accepted) {
        TableUtils::resizeColumnsToContents(ui->patientTableView);
        refreshStatus();
    }
}

void PatientWindow::onModifyClicked()
{
    const int row = currentSelectedRow();
    if (row < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("请先在表格中选中要修改的患者"));
        return;
    }

    const int id = m_viewModel->tableModel()->idAt(row);
    if (id < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("未获取到有效的患者记录"));
        return;
    }

    PatientEditDialog dialog(PatientEditDialog::EditMode, this);
    dialog.setPatientId(id);
    if (dialog.exec() == QDialog::Accepted) {
        TableUtils::resizeColumnsToContents(ui->patientTableView);
        refreshStatus();
    }
}

void PatientWindow::onDeleteClicked()
{
    const int row = currentSelectedRow();
    if (row < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("请先在表格中选中要删除的患者"));
        return;
    }

    const int id = m_viewModel->tableModel()->idAt(row);
    const QString name = m_viewModel->tableModel()->patientAt(row).name;

    QMessageBox box(QMessageBox::Question, QStringLiteral("删除确认"),
                    QStringLiteral("确定要删除患者「%1」吗？删除后不可恢复。").arg(name),
                    QMessageBox::Yes | QMessageBox::No, this);
    box.setButtonText(QMessageBox::Yes, QStringLiteral("确定删除"));
    box.setButtonText(QMessageBox::No, QStringLiteral("取消"));
    if (box.exec() != QMessageBox::Yes) {
        return;
    }

    QString err;
    if (!m_viewModel->deletePatient(id, &err)) {
        showWarning(QStringLiteral("删除失败"), err);
        return;
    }

    refreshStatus();
    showInfo(QStringLiteral("提示"), QStringLiteral("删除成功"));
}

void PatientWindow::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}

void PatientWindow::showInfo(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Information, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}
