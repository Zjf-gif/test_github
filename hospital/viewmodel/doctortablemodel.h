#ifndef DOCTORTABLEMODEL_H
#define DOCTORTABLEMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * DoctorTableModel —— 医生表格数据模型（选做模块）
 * 继承 QAbstractTableModel，禁止使用 QSqlTableModel。
 * ==================================================================
 */

#include <QAbstractTableModel>
#include <QHash>
#include <QList>

#include "model/doctormodel.h"

class DoctorTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Column {
        ColId = 0,
        ColName,
        ColDepartment,
        ColTitle,
        ColPhone,
        ColumnCount
    };

    explicit DoctorTableModel(QObject *parent = nullptr);

    void setDoctors(const QList<DoctorData> &doctors);
    void setDepartmentNames(const QHash<int, QString> &names);

    DoctorData doctorAt(int row) const;
    int idAt(int row) const;

    void updateDoctorAt(int row, const DoctorData &data);
    void appendDoctor(const DoctorData &data);
    void removeDoctorAt(int row);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

private:
    QList<DoctorData>  m_doctors;
    QHash<int, QString> m_deptNames;   // 科室 id -> 科室名称
};

#endif // DOCTORTABLEMODEL_H
