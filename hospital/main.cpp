#include "view/logindialog.h"
#include "view/welcomewindow.h"

#include "common/appstyle.h"
#include "model/databasemanager.h"

#include <QApplication>
#include <QEventLoop>
#include <QMessageBox>

/*
 * 程序入口
 * ------------------------------------------------------------------
 * 1. 设置全局样式表（集中管理，方便统一更换配色）
 * 2. 初始化数据库：自动检测 hospital.db，不存在则创建、建表、插入管理员
 * 3. 显示登录窗口，登录成功后进入欢迎主菜单
 * 4. 欢迎主菜单点击返回时，重新显示登录窗口（栈式跳转，不重复创建窗口）
 * ------------------------------------------------------------------
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName(QStringLiteral("诊疗测试系统"));

    // 全局样式表
    a.setStyleSheet(AppStyle::globalStyleSheet());

    // 数据库初始化（失败友好提示，不崩溃）
    if (!DatabaseManager::instance().init()) {
        QMessageBox box(QMessageBox::Critical, QStringLiteral("数据库错误"),
                        DatabaseManager::instance().errorString(),
                        QMessageBox::Ok);
        box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
        box.exec();
        return 1;
    }

    // 登录 → 欢迎主菜单 循环（栈式跳转，避免递归创建窗口）
    bool running = true;
    while (running) {
        LoginDialog login;
        if (login.exec() != QDialog::Accepted) {
            break;      // 用户关闭登录窗口，退出程序
        }

        WelcomeWindow welcome;
        welcome.setCurrentUser(login.loginUserName());

        bool backToLogin = false;
        QObject::connect(&welcome, &WelcomeWindow::backToLogin, [&backToLogin]() {
            backToLogin = true;
        });

        welcome.show();
        // 使用局部事件循环等待欢迎窗口关闭
        QEventLoop loop;
        QObject::connect(&welcome, &WelcomeWindow::destroyed, &loop, &QEventLoop::quit);
        QObject::connect(&welcome, &WelcomeWindow::backToLogin, &loop, &QEventLoop::quit);
        loop.exec();

        if (!backToLogin) {
            running = false;    // 直接关闭欢迎窗口，退出程序
        }
    }

    DatabaseManager::instance().close();
    return 0;
}
