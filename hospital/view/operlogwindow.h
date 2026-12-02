#ifndef OPERLOGWINDOW_H
#define OPERLOGWINDOW_H

/*
 * ============================= View 层 =============================
 * OperLogWindow —— 操作日志查询窗口（选做模块）
 * 只提供查询，不可编辑、不可删除日志。
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class OperLogWindow;
}

class OperLogViewModel;

class OperLogWindow : public QDialog
{
    Q_OBJECT

public:
    explicit OperLogWindow(QWidget *parent = nullptr);
    ~OperLogWindow() override;

private slots:
    void onBackClicked();
    void onSearchClicked();
    void onClearClicked();

private:
    void setupUiStyle();
    void refreshStatus();
    void showWarning(const QString &title, const QString &text);

    Ui::OperLogWindow *ui;
    OperLogViewModel  *m_viewModel;
};

#endif // OPERLOGWINDOW_H
