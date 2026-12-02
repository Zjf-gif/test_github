#ifndef DOCTORVIEWMODEL_H
#define DOCTORVIEWMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * DoctorViewModel —— 医生管理视图模型（选做模块）
 * ==================================================================
 */

#include <QHash>
#include <QObject>
#include <QString>

#include "model/doctormodel.h"

class DoctorTableModel;

class DoctorViewModel : public QObject
{
    Q_OBJECT

public:
    explicit DoctorViewModel(QObject *parent = nullptr);
    ~DoctorViewModel() override;

    DoctorTableModel *tableModel() const;

    bool loadAll();
    bool search(const QString &keyword);

    bool addDoctor(const DoctorData &data, QString *errorMsg, QString *invalidField);
    bool updateDoctor(const DoctorData &data, QString *errorMsg, QString *invalidField);
    bool deleteDoctor(int id, QString *errorMsg);
    bool doctorById(int id, DoctorData *out, QString *errorMsg);

    // 科室下拉数据：id -> 名称
    QHash<int, QString> departmentMap() const;

    QString lastError() const;

private:
    DoctorModel      *m_model;
    DoctorTableModel *m_tableModel;
    QString           m_lastError;
};

#endif // DOCTORVIEWMODEL_H
