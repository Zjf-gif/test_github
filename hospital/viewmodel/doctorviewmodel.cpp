#include "viewmodel/doctorviewmodel.h"
#include "viewmodel/doctortablemodel.h"
#include "viewmodel/logviewmodel.h"
#include "model/departmentmodel.h"

DoctorViewModel::DoctorViewModel(QObject *parent)
    : QObject(parent)
    , m_model(new DoctorModel())
    , m_tableModel(new DoctorTableModel(this))
{
}

DoctorViewModel::~DoctorViewModel()
{
    delete m_model;
    m_model = nullptr;
}

DoctorTableModel *DoctorViewModel::tableModel() const
{
    return m_tableModel;
}

QHash<int, QString> DoctorViewModel::departmentMap() const
{
    QHash<int, QString> map;
    DepartmentModel deptModel;
    const QList<DepartmentData> list = deptModel.queryAll();
    for (const DepartmentData &d : list) {
        map.insert(d.id, d.deptName);
    }
    return map;
}

bool DoctorViewModel::loadAll()
{
    QString err;
    const QList<DoctorData> list = m_model->queryAll(&err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setDepartmentNames(departmentMap());
    m_tableModel->setDoctors(list);
    return true;
}

bool DoctorViewModel::search(const QString &keyword)
{
    const QString kw = keyword.trimmed();
    if (kw.isEmpty()) {
        return loadAll();
    }

    QString err;
    const QList<DoctorData> list = m_model->searchByName(kw, &err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setDepartmentNames(departmentMap());
    m_tableModel->setDoctors(list);
    LogViewModel::instance().log(QStringLiteral("查询"),
                                 QStringLiteral("查询医生，关键词：%1，结果 %2 条")
                                     .arg(kw).arg(list.size()));
    return true;
}

bool DoctorViewModel::addDoctor(const DoctorData &data, QString *errorMsg, QString *invalidField)
{
    QString msg;
    QString field;
    if (!m_model->validate(data, &msg, &field)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = field;
        return false;
    }

    const int newId = m_model->insertDoctor(data, &msg);
    if (newId < 0) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }

    DoctorData saved = data;
    saved.id = newId;
    m_tableModel->setDepartmentNames(departmentMap());
    m_tableModel->appendDoctor(saved);

    LogViewModel::instance().log(QStringLiteral("新增"),
                                 QStringLiteral("新增医生：%1").arg(saved.name));
    return true;
}

bool DoctorViewModel::updateDoctor(const DoctorData &data, QString *errorMsg, QString *invalidField)
{
    QString msg;
    QString field;
    if (!m_model->validate(data, &msg, &field)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = field;
        return false;
    }

    if (!m_model->updateDoctor(data, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }

    for (int row = 0; row < m_tableModel->rowCount(); ++row) {
        if (m_tableModel->idAt(row) == data.id) {
            m_tableModel->updateDoctorAt(row, data);
            break;
        }
    }

    LogViewModel::instance().log(QStringLiteral("修改"),
                                 QStringLiteral("修改医生：%1（ID：%2）")
                                     .arg(data.name).arg(data.id));
    return true;
}

bool DoctorViewModel::deleteDoctor(int id, QString *errorMsg)
{
    QString msg;
    if (!m_model->deleteDoctor(id, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }

    for (int row = 0; row < m_tableModel->rowCount(); ++row) {
        if (m_tableModel->idAt(row) == id) {
            m_tableModel->removeDoctorAt(row);
            break;
        }
    }

    LogViewModel::instance().log(QStringLiteral("删除"),
                                 QStringLiteral("删除医生，ID：%1").arg(id));
    return true;
}

bool DoctorViewModel::doctorById(int id, DoctorData *out, QString *errorMsg)
{
    QString msg;
    if (!m_model->queryById(id, out, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }
    return true;
}

QString DoctorViewModel::lastError() const
{
    return m_lastError;
}
