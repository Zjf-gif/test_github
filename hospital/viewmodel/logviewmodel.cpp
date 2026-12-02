#include "viewmodel/logviewmodel.h"
#include "model/operlogmodel.h"

LogViewModel &LogViewModel::instance()
{
    static LogViewModel vm;
    return vm;
}

LogViewModel::LogViewModel()
    : m_currentUser(QStringLiteral("system"))
{
}

void LogViewModel::setCurrentUser(const QString &userName)
{
    m_currentUser = userName.isEmpty() ? QStringLiteral("system") : userName;
}

QString LogViewModel::currentUser() const
{
    return m_currentUser;
}

void LogViewModel::log(const QString &opType, const QString &opContent)
{
#ifdef ENABLE_OPTIONAL_MODULES
    OperLogModel model;
    // 日志写入失败不影响主流程，仅忽略
    model.addLog(m_currentUser, opType, opContent);
#else
    Q_UNUSED(opType)
    Q_UNUSED(opContent)
#endif
}
