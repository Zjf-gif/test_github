#ifndef PATIENTWINDOW_H
#define PATIENTWINDOW_H

/*
 * ============================= View 层 =============================
 * PatientWindow —— 患者管理窗口
 * ------------------------------------------------------------------
 * 顶部：搜索框 + 查找 / 添加 / 删除 / 修改 按钮
 * 下方：QTableView 展示患者列表
 * 左上角返回箭头按钮返回欢迎主菜单。
 *
 * 本类不写任何 SQL，所有数据请求交给 PatientViewModel。
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class PatientWindow;
}

class PatientViewModel;

class PatientWindow : public QDialog
{
    Q_OBJECT

public:
    explicit PatientWindow(QWidget *parent = nullptr);
    ~PatientWindow() override;

private slots:
    void onBackClicked();
    void onSearchClicked();
    void onAddClicked();
    void onDeleteClicked();
    void onModifyClicked();

private:
    void setupUiStyle();
    void refreshStatus();
    int  currentSelectedRow() const;      // 当前选中行，-1 表示未选中
    void showWarning(const QString &title, const QString &text);
    void showInfo(const QString &title, const QString &text);

    Ui::PatientWindow *ui;
    PatientViewModel  *m_viewModel;
};

#endif // PATIENTWINDOW_H
