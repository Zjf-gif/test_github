#include "viewmodel/doctortablemodel.h"

DoctorTableModel::DoctorTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void DoctorTableModel::setDoctors(const QList<DoctorData> &doctors)
{
    beginResetModel();
    m_doctors = doctors;
    endResetModel();
}

void DoctorTableModel::setDepartmentNames(const QHash<int, QString> &names)
{
    m_deptNames = names;
    if (!m_doctors.isEmpty()) {
        emit dataChanged(index(0, ColDepartment),
                         index(m_doctors.size() - 1, ColDepartment));
    }
}

DoctorData DoctorTableModel::doctorAt(int row) const
{
    if (row < 0 || row >= m_doctors.size()) {
        return DoctorData();
    }
    return m_doctors.at(row);
}

int DoctorTableModel::idAt(int row) const
{
    if (row < 0 || row >= m_doctors.size()) {
        return -1;
    }
    return m_doctors.at(row).id;
}

void DoctorTableModel::updateDoctorAt(int row, const DoctorData &data)
{
    if (row < 0 || row >= m_doctors.size()) {
        return;
    }
    m_doctors[row] = data;
    emit dataChanged(index(row, 0), index(row, ColumnCount - 1));
}

void DoctorTableModel::appendDoctor(const DoctorData &data)
{
    const int row = m_doctors.size();
    beginInsertRows(QModelIndex(), row, row);
    m_doctors.append(data);
    endInsertRows();
}

void DoctorTableModel::removeDoctorAt(int row)
{
    if (row < 0 || row >= m_doctors.size()) {
        return;
    }
    beginRemoveRows(QModelIndex(), row, row);
    m_doctors.removeAt(row);
    endRemoveRows();
}

int DoctorTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_doctors.size();
}

int DoctorTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return ColumnCount;
}

QVariant DoctorTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_doctors.size()) {
        return QVariant();
    }

    const DoctorData &d = m_doctors.at(index.row());

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
        case ColId:         return d.id;
        case ColName:       return d.name;
        case ColDepartment: return m_deptNames.value(d.departmentId, QStringLiteral("-"));
        case ColTitle:      return d.title;
        case ColPhone:      return d.phone;
        default:            return QVariant();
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

QVariant DoctorTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    if (orientation == Qt::Horizontal) {
        switch (section) {
        case ColId:         return QStringLiteral("ID");
        case ColName:       return QStringLiteral("姓名");
        case ColDepartment: return QStringLiteral("所属科室");
        case ColTitle:      return QStringLiteral("职称");
        case ColPhone:      return QStringLiteral("手机号");
        default:            return QVariant();
        }
    }
    return section + 1;
}

Qt::ItemFlags DoctorTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}
