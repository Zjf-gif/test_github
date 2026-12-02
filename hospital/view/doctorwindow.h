#ifndef DOCTORWINDOW_H
#define DOCTORWINDOW_H

/*
 * ============================= View 层 =============================
 * DoctorWindow —— 医生管理窗口（选做模块）
 * 结构与患者管理窗口完全一致。
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class DoctorWindow;
}

class DoctorViewModel;

class DoctorWindow : public QDialog
{
    Q_OBJECT

public:
    explicit DoctorWindow(QWidget *parent = nullptr);
    ~DoctorWindow() override;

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

    Ui::DoctorWindow *ui;
    DoctorViewModel  *m_viewModel;
};

#endif // DOCTORWINDOW_H
