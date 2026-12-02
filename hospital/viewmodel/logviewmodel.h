#ifndef LOGVIEWMODEL_H
#define LOGVIEWMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * LogViewModel —— 操作日志记录器（全局单例）
 * ------------------------------------------------------------------
 * 供各 ViewModel 调用，统一写入操作日志，View 层不直接接触日志表。
 * 选做模块：可通过 ENABLE_OPTIONAL_MODULES 宏关闭日志记录。
 * ==================================================================
 */

#include <QString>

class LogViewModel
{
public:
    static LogViewModel &instance();

    // 设置当前登录用户（登录成功后调用）
    void setCurrentUser(const QString &userName);
    QString currentUser() const;

    // 记录一条操作日志
    void log(const QString &opType, const QString &opContent);

private:
    LogViewModel();
    QString m_currentUser;
};

#endif // LOGVIEWMODEL_H
