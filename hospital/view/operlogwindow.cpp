#include "view/operlogwindow.h"
#include "ui_operlogwindow.h"

#include "common/appstyle.h"
#include "common/tableutils.h"
#include "viewmodel/operlogviewmodel.h"
#include "viewmodel/operlogtablemodel.h"

#include <QMessageBox>

OperLogWindow::OperLogWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::OperLogWindow)
    , m_viewModel(new OperLogViewModel(this))
{
    ui->setupUi(this);

    setFixedSize(900, 580);
    setWindowTitle(QStringLiteral("日志查询"));

    // 去掉标题栏右上角的“?”上下文帮助按钮，保留关闭按钮
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    setupUiStyle();

    ui->logTableView->setModel(m_viewModel->tableModel());
    TableUtils::applyStyle(ui->logTableView, QStringLiteral("暂无操作日志"));

    connect(ui->backButton, &QPushButton::clicked, this, &OperLogWindow::onBackClicked);
    connect(ui->searchButton, &QPushButton::clicked, this, &OperLogWindow::onSearchClicked);
    connect(ui->searchEdit, &QLineEdit::returnPressed, this, &OperLogWindow::onSearchClicked);
    connect(ui->clearButton, &QPushButton::clicked, this, &OperLogWindow::onClearClicked);

    if (!m_viewModel->loadAll()) {
        showWarning(QStringLiteral("加载失败"), m_viewModel->lastError());
    }
    TableUtils::resizeColumnsToContents(ui->logTableView);
    refreshStatus();
}

OperLogWindow::~OperLogWindow()
{
    delete ui;
}

void OperLogWindow::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));
    ui->backButton->setStyleSheet(AppStyle::backButtonStyle());
    ui->clearButton->setStyleSheet(AppStyle::dangerButtonStyle());
    ui->statusLabel->setStyleSheet(QStringLiteral(
        "QLabel { color: #8A9099; font-size: 12px; background-color: transparent; }"));
}

void OperLogWindow::refreshStatus()
{
    ui->statusLabel->setText(QStringLiteral("共 %1 条记录")
                                 .arg(m_viewModel->tableModel()->rowCount()));
}

void OperLogWindow::onBackClicked()
{
    close();
}

void OperLogWindow::onSearchClicked()
{
    if (!m_viewModel->search(ui->searchEdit->text())) {
        showWarning(QStringLiteral("查找失败"), m_viewModel->lastError());
        return;
    }
    TableUtils::resizeColumnsToContents(ui->logTableView);
    refreshStatus();
}

void OperLogWindow::onClearClicked()
{
    // 二次确认，避免误操作清空全部日志
    QMessageBox box(QMessageBox::Question, QStringLiteral("清空日志"),
                    QStringLiteral("确定要清空全部操作日志吗？该操作不可恢复。"),
                    QMessageBox::Yes | QMessageBox::No, this);
    box.setButtonText(QMessageBox::Yes, QStringLiteral("确定清空"));
    box.setButtonText(QMessageBox::No, QStringLiteral("取消"));
    if (box.exec() != QMessageBox::Yes) {
        return;
    }

    if (!m_viewModel->clearAll()) {
        showWarning(QStringLiteral("清空失败"), m_viewModel->lastError());
        return;
    }

    // 清空后同步清掉搜索框，避免残留关键字导致列表看起来仍为空
    ui->searchEdit->clear();
    TableUtils::resizeColumnsToContents(ui->logTableView);
    refreshStatus();
}

void OperLogWindow::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}
