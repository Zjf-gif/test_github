#ifndef PATIENTTABLEMODEL_H
#define PATIENTTABLEMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * PatientTableModel —— 患者表格数据模型
 * ------------------------------------------------------------------
 * 继承 QAbstractTableModel（禁止使用 QSqlTableModel），
 * 只负责把 PatientData 列表适配成表格行列数据，供 QTableView 展示。
 *
 * 规避 BUG：
 *   - 实现 data() / rowCount() / columnCount() / headerData() / setData() / flags()
 *   - 增删改后使用 beginInsertRows / beginRemoveRows / dataChanged 精确通知视图，
 *     禁止过度调用 reset()，避免闪烁与选中丢失。
 * ==================================================================
 */

#include <QAbstractTableModel>
#include <QList>

#include "model/patientmodel.h"

class PatientTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Column {
        ColId = 0,
        ColName,
        ColIdCard,
        ColGender,
        ColBirthday,
        ColHeight,
        ColWeight,
        ColPhone,
        ColumnCount
    };

    explicit PatientTableModel(QObject *parent = nullptr);

    // 整体替换数据（查询 / 刷新后调用）
    void setPatients(const QList<PatientData> &patients);

    // 取指定行数据
    PatientData patientAt(int row) const;

    // 取指定行主键
    int idAt(int row) const;

    // 单行更新（修改成功后调用，只发 dataChanged，不 reset）
    void updatePatientAt(int row, const PatientData &data);

    // 追加一行（新增成功后调用）
    void appendPatient(const PatientData &data);

    // 删除一行
    void removePatientAt(int row);

    // QAbstractTableModel 接口
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

private:
    QList<PatientData> m_patients;
};

#endif // PATIENTTABLEMODEL_H
