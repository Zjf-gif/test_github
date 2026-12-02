#include "viewmodel/patientviewmodel.h"
#include "viewmodel/patienttablemodel.h"
#include "viewmodel/logviewmodel.h"

PatientViewModel::PatientViewModel(QObject *parent)
    : QObject(parent)
    , m_model(new PatientModel())
    , m_tableModel(new PatientTableModel(this))
{
}

PatientViewModel::~PatientViewModel()
{
    delete m_model;
    m_model = nullptr;
}

PatientTableModel *PatientViewModel::tableModel() const
{
    return m_tableModel;
}

bool PatientViewModel::loadAll()
{
    QString err;
    const QList<PatientData> list = m_model->queryAll(&err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setPatients(list);
    return true;
}

bool PatientViewModel::search(const QString &keyword)
{
    const QString kw = keyword.trimmed();
    if (kw.isEmpty()) {
        return loadAll();
    }

    QString err;
    const QList<PatientData> list = m_model->searchByName(kw, &err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setPatients(list);
    LogViewModel::instance().log(QStringLiteral("查询"),
                                 QStringLiteral("查询患者，关键词：%1，结果 %2 条")
                                     .arg(kw).arg(list.size()));
    return true;
}

bool PatientViewModel::addPatient(const PatientData &data, QString *errorMsg, QString *invalidField)
{
    // 1. 数据校验
    QString msg;
    QString field;
    if (!m_model->validate(data, &msg, &field)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = field;
        return false;
    }

    // 2. 写入数据库（Model 内部已做唯一性预校验）
    const int newId = m_model->insertPatient(data, &msg);
    if (newId < 0) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = QStringLiteral("idCard");
        return false;
    }

    // 3. 表格追加一行（精确通知视图，不 reset）
    PatientData saved = data;
    saved.id = newId;
    m_tableModel->appendPatient(saved);

    // 4. 写操作日志
    LogViewModel::instance().log(QStringLiteral("新增"),
                                 QStringLiteral("新增患者：%1（身份证：%2）")
                                     .arg(saved.name, saved.idCard));
    return true;
}

bool PatientViewModel::updatePatient(const PatientData &data, QString *errorMsg, QString *invalidField)
{
    QString msg;
    QString field;
    if (!m_model->validate(data, &msg, &field)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = field;
        return false;
    }

    if (!m_model->updatePatient(data, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = QStringLiteral("idCard");
        return false;
    }

    // 定位表格中对应行并更新（只发 dataChanged）
    for (int row = 0; row < m_tableModel->rowCount(); ++row) {
        if (m_tableModel->idAt(row) == data.id) {
            m_tableModel->updatePatientAt(row, data);
            break;
        }
    }

    LogViewModel::instance().log(QStringLiteral("修改"),
                                 QStringLiteral("修改患者：%1（ID：%2）")
                                     .arg(data.name).arg(data.id));
    return true;
}

bool PatientViewModel::deletePatient(int id, QString *errorMsg)
{
    QString msg;
    if (!m_model->deletePatient(id, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }

    for (int row = 0; row < m_tableModel->rowCount(); ++row) {
        if (m_tableModel->idAt(row) == id) {
            m_tableModel->removePatientAt(row);
            break;
        }
    }

    LogViewModel::instance().log(QStringLiteral("删除"),
                                 QStringLiteral("删除患者，ID：%1").arg(id));
    return true;
}

bool PatientViewModel::patientById(int id, PatientData *out, QString *errorMsg)
{
    QString msg;
    if (!m_model->queryById(id, out, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }
    return true;
}

QString PatientViewModel::lastError() const
{
    return m_lastError;
}
