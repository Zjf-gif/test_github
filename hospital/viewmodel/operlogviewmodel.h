#ifndef OPERLOGVIEWMODEL_H
#define OPERLOGVIEWMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * OperLogViewModel —— 操作日志查询视图模型（选做模块）
 * 只提供查询接口，不提供修改 / 删除接口。
 * ==================================================================
 */

#include <QObject>
#include <QString>

#include "model/operlogmodel.h"

class OperLogTableModel;

class OperLogViewModel : public QObject
{
    Q_OBJECT

public:
    explicit OperLogViewModel(QObject *parent = nullptr);
    ~OperLogViewModel() override;

    OperLogTableModel *tableModel() const;

    bool loadAll();
    bool search(const QString &keyword);

    // 清空全部日志，成功后自动刷新列表
    bool clearAll();

    QString lastError() const;

private:
    OperLogModel      *m_model;
    OperLogTableModel *m_tableModel;
    QString            m_lastError;
};

#endif // OPERLOGVIEWMODEL_H
