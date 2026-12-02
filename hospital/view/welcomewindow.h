#ifndef WELCOMEWINDOW_H
#define WELCOMEWINDOW_H

/*
 * ============================= View 层 =============================
 * WelcomeWindow —— 欢迎主菜单窗口
 * ------------------------------------------------------------------
 * 三个功能卡片按钮：科室管理 / 医生管理 / 患者管理，另有日志查询按钮。
 * 左上角返回箭头按钮返回登录界面。
 * 底部固定显示开发者姓名学号（灰色居中）。
 * ==================================================================
 */

#include <QWidget>

namespace Ui {
class WelcomeWindow;
}

class WelcomeWindow : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeWindow(QWidget *parent = nullptr);
    ~WelcomeWindow() override;

    // 设置当前登录用户显示
    void setCurrentUser(const QString &userName);

signals:
    void backToLogin();     // 返回登录界面

private slots:
    void onBackClicked();
    void onOpenDepartment();
    void onOpenDoctor();
    void onOpenPatient();
    void onOpenLog();

private:
    void setupUiStyle();

    Ui::WelcomeWindow *ui;
};

#endif // WELCOMEWINDOW_H
