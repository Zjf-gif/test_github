#ifndef DEPARTMENTWINDOW_H
#define DEPARTMENTWINDOW_H

/*
 * ============================= View 层 =============================
 * DepartmentWindow —— 科室管理窗口（选做模块）
 * 结构与患者管理窗口完全一致：搜索框 + 查找/添加/删除/修改 + TableView
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class DepartmentWindow;
}

class DepartmentViewModel;

class DepartmentWindow : public QDialog
{
    Q_OBJECT

public:
    explicit DepartmentWindow(QWidget *parent = nullptr);
    ~DepartmentWindow() override;

private slots:
    void onBackClicked();
    void onSearchClicked();
    void onAddClicked();
    void onDeleteClicked();
    void onModifyClicked();

private:
    void setupUiStyle();
    void refreshStatus();
    int  currentSelectedRow() const;
    void showWarning(const QString &title, const QString &text);
    void showInfo(const QString &title, const QString &text);

    Ui::DepartmentWindow *ui;
    DepartmentViewModel  *m_viewModel;
};

#endif // DEPARTMENTWINDOW_H
