#include "viewmodel/departmenttablemodel.h"

DepartmentTableModel::DepartmentTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void DepartmentTableModel::setDepartments(const QList<DepartmentData> &departments)
{
    beginResetModel();
    m_departments = departments;
    endResetModel();
}

DepartmentData DepartmentTableModel::departmentAt(int row) const
{
    if (row < 0 || row >= m_departments.size()) {
        return DepartmentData();
    }
    return m_departments.at(row);
}

int DepartmentTableModel::idAt(int row) const
{
    if (row < 0 || row >= m_departments.size()) {
        return -1;
    }
    return m_departments.at(row).id;
}

void DepartmentTableModel::updateDepartmentAt(int row, const DepartmentData &data)
{
    if (row < 0 || row >= m_departments.size()) {
        return;
    }
    m_departments[row] = data;
    emit dataChanged(index(row, 0), index(row, ColumnCount - 1));
}

void DepartmentTableModel::appendDepartment(const DepartmentData &data)
{
    const int row = m_departments.size();
    beginInsertRows(QModelIndex(), row, row);
    m_departments.append(data);
    endInsertRows();
}

void DepartmentTableModel::removeDepartmentAt(int row)
{
    if (row < 0 || row >= m_departments.size()) {
        return;
    }
    beginRemoveRows(QModelIndex(), row, row);
    m_departments.removeAt(row);
    endRemoveRows();
}

int DepartmentTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_departments.size();
}

int DepartmentTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return ColumnCount;
}

QVariant DepartmentTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_departments.size()) {
        return QVariant();
    }

    const DepartmentData &d = m_departments.at(index.row());

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
        case ColId:   return d.id;
        case ColName: return d.deptName;
        case ColDesc: return d.deptDesc;
        default:      return QVariant();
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

QVariant DepartmentTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    if (orientation == Qt::Horizontal) {
        switch (section) {
        case ColId:   return QStringLiteral("ID");
        case ColName: return QStringLiteral("科室名称");
        case ColDesc: return QStringLiteral("科室描述");
        default:      return QVariant();
        }
    }
    return section + 1;
}

Qt::ItemFlags DepartmentTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}
