#ifndef OPERLOGMODEL_H
#define OPERLOGMODEL_H

/*
 * ============================ Model 层 ============================
 * OperLogModel —— 操作日志表（oper_log）数据访问（选做模块）
 * ------------------------------------------------------------------
 * 日志只允许写入与查询，不提供修改 / 删除接口。
 * ==================================================================
 */

#include <QList>
#include <QString>

struct OperLogData
{
    int     id        = -1;   // 主键
    QString opUser;           // 操作人
    QString opTime;           // 操作时间 yyyy/MM/dd hh:mm:ss
    QString opType;           // 操作类型：登录 / 新增 / 删除 / 修改 / 查询
    QString opContent;        // 操作内容
};

class OperLogModel
{
public:
    OperLogModel();

    // 写入一条操作日志
    bool addLog(const QString &opUser, const QString &opType,
                const QString &opContent, QString *errorMsg = nullptr);

    // 查询全部日志（按时间倒序）
    QList<OperLogData> queryAll(QString *errorMsg = nullptr);

    // 按关键字模糊查询（操作人 / 类型 / 内容）
    QList<OperLogData> search(const QString &keyword, QString *errorMsg = nullptr);

    // 清空全部操作日志（仅日志查询模块使用）
    bool clearAll(QString *errorMsg = nullptr);

    QString lastError() const { return m_lastError; }

private:
    QString m_lastError;
};

#endif // OPERLOGMODEL_H
