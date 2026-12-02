#ifndef DEPARTMENTTABLEMODEL_H
#define DEPARTMENTTABLEMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * DepartmentTableModel —— 科室表格数据模型（选做模块）
 * ==================================================================
 */

#include <QAbstractTableModel>
#include <QList>

#include "model/departmentmodel.h"

class DepartmentTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Column {
        ColId = 0,
        ColName,
        ColDesc,
        ColumnCount
    };

    explicit DepartmentTableModel(QObject *parent = nullptr);

    void setDepartments(const QList<DepartmentData> &departments);

    DepartmentData departmentAt(int row) const;
    int idAt(int row) const;

    void updateDepartmentAt(int row, const DepartmentData &data);
    void appendDepartment(const DepartmentData &data);
    void removeDepartmentAt(int row);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

private:
    QList<DepartmentData> m_departments;
};

#endif // DEPARTMENTTABLEMODEL_H
