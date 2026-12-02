#include "viewmodel/patienttablemodel.h"

#include <QBrush>
#include <QColor>

PatientTableModel::PatientTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void PatientTableModel::setPatients(const QList<PatientData> &patients)
{
    // 数据整体替换：使用 reset 会丢失选中，这里用 beginResetModel 仅在整体刷新时使用，
    // 增删改单条数据时走 appendPatient / removePatientAt / updatePatientAt，避免闪烁。
    beginResetModel();
    m_patients = patients;
    endResetModel();
}

PatientData PatientTableModel::patientAt(int row) const
{
    if (row < 0 || row >= m_patients.size()) {
        return PatientData();
    }
    return m_patients.at(row);
}

int PatientTableModel::idAt(int row) const
{
    if (row < 0 || row >= m_patients.size()) {
        return -1;
    }
    return m_patients.at(row).id;
}

void PatientTableModel::updatePatientAt(int row, const PatientData &data)
{
    if (row < 0 || row >= m_patients.size()) {
        return;
    }
    m_patients[row] = data;
    // 精确通知视图刷新该行，不 reset，避免闪烁与选中丢失
    emit dataChanged(index(row, 0), index(row, ColumnCount - 1));
}

void PatientTableModel::appendPatient(const PatientData &data)
{
    const int row = m_patients.size();
    beginInsertRows(QModelIndex(), row, row);
    m_patients.append(data);
    endInsertRows();
}

void PatientTableModel::removePatientAt(int row)
{
    if (row < 0 || row >= m_patients.size()) {
        return;
    }
    beginRemoveRows(QModelIndex(), row, row);
    m_patients.removeAt(row);
    endRemoveRows();
}

int PatientTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_patients.size();
}

int PatientTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return ColumnCount;
}

QVariant PatientTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_patients.size()) {
        return QVariant();
    }

    const PatientData &d = m_patients.at(index.row());

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
        case ColId:       return d.id;
        case ColName:     return d.name;
        case ColIdCard:   return d.idCard;
        case ColGender:   return d.gender;
        case ColBirthday: return d.birthday;
        case ColHeight:   return QString::number(d.height, 'f', 1);
        case ColWeight:   return QString::number(d.weight, 'f', 1);
        case ColPhone:    return d.phone;
        default:          return QVariant();
        }
    }

    if (role == Qt::TextAlignmentRole) {
        switch (index.column()) {
        case ColId:
        case ColHeight:
        case ColWeight:
            return QVariant(int(Qt::AlignCenter));
        default:
            return QVariant(int(Qt::AlignLeft | Qt::AlignVCenter));
        }
    }

    if (role == Qt::ToolTipRole) {
        return data(index, Qt::DisplayRole);
    }

    return QVariant();
}

QVariant PatientTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) {
        return QVariant();
    }

    if (orientation == Qt::Horizontal) {
        switch (section) {
        case ColId:       return QStringLiteral("ID");
        case ColName:     return QStringLiteral("姓名");
        case ColIdCard:   return QStringLiteral("身份证号");
        case ColGender:   return QStringLiteral("性别");
        case ColBirthday: return QStringLiteral("出生日期");
        case ColHeight:   return QStringLiteral("身高(cm)");
        case ColWeight:   return QStringLiteral("体重(kg)");
        case ColPhone:    return QStringLiteral("手机号");
        default:          return QVariant();
        }
    }
    return section + 1;
}

bool PatientTableModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole) {
        return false;
    }
    if (index.row() < 0 || index.row() >= m_patients.size()) {
        return false;
    }

    PatientData &d = m_patients[index.row()];
    switch (index.column()) {
    case ColName:     d.name = value.toString(); break;
    case ColIdCard:   d.idCard = value.toString(); break;
    case ColGender:   d.gender = value.toString(); break;
    case ColBirthday: d.birthday = value.toString(); break;
    case ColHeight:   d.height = value.toDouble(); break;
    case ColWeight:   d.weight = value.toDouble(); break;
    case ColPhone:    d.phone = value.toString(); break;
    default:
        return false;
    }

    emit dataChanged(index, index);
    return true;
}

Qt::ItemFlags PatientTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    // 表格禁止直接编辑，只通过编辑弹窗修改数据
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}
