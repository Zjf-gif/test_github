#ifndef OPERLOGTABLEMODEL_H
#define OPERLOGTABLEMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * OperLogTableModel —— 操作日志表格数据模型（选做模块）
 * 只读模型：不提供 setData，日志不可编辑。
 * ==================================================================
 */

#include <QAbstractTableModel>
#include <QList>

#include "model/operlogmodel.h"

class OperLogTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Column {
        ColId = 0,
        ColUser,
        ColTime,
        ColType,
        ColContent,
        ColumnCount
    };

    explicit OperLogTableModel(QObject *parent = nullptr);

    void setLogs(const QList<OperLogData> &logs);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

private:
    QList<OperLogData> m_logs;
};

#endif // OPERLOGTABLEMODEL_H
