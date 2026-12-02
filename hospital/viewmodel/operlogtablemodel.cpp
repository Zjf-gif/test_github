#include "viewmodel/operlogtablemodel.h"

OperLogTableModel::OperLogTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void OperLogTableModel::setLogs(const QList<OperLogData> &logs)
{
    beginResetModel();
    m_logs = logs;
    endResetModel();
}

int OperLogTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_logs.size();
}

int OperLogTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return ColumnCount;
}

QVariant OperLogTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_logs.size()) {
        return QVariant();
    }

    const OperLogData &d = m_logs.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColId:      return d.id;
        case ColUser:    return d.opUser;
        case ColTime:    return d.opTime;
        case ColType:    return d.opType;
        case ColContent: return d.opContent;
        default:         return QVariant();
        }
    }

    if (role == Qt::TextAlignmentRole) {
        if (index.column() == ColId) {
            return QVariant(int(Qt::AlignCenter));
        }
        return QVariant(int(Qt::AlignLeft | Qt::AlignVCenter));
    }

    if (role == Qt::ToolTipRole) {
        return data(index, Qt::DisplayRole);
    }

    return QVariant();
}

QVariant OperLogTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    if (orientation == Qt::Horizontal) {
        switch (section) {
        case ColId:      return QStringLiteral("ID");
        case ColUser:    return QStringLiteral("操作人");
        case ColTime:    return QStringLiteral("操作时间");
        case ColType:    return QStringLiteral("操作类型");
        case ColContent: return QStringLiteral("操作内容");
        default:         return QVariant();
        }
    }
    return section + 1;
}

Qt::ItemFlags OperLogTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    // 日志只读
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}
