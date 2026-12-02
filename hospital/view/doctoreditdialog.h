#ifndef DOCTOREDITDIALOG_H
#define DOCTOREDITDIALOG_H

/*
 * ============================= View 层 =============================
 * DoctorEditDialog —— 编辑医生信息对话框（模态，选做模块）
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class DoctorEditDialog;
}

class DoctorViewModel;

class DoctorEditDialog : public QDialog
{
    Q_OBJECT

public:
    enum Mode {
        AddMode = 0,
        EditMode
    };

    explicit DoctorEditDialog(Mode mode, QWidget *parent = nullptr);
    ~DoctorEditDialog() override;

    void setDoctorId(int id);

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupUiStyle();
    void loadDepartments();
    void clearForm();
    void fillForm(int id);
    void markInvalid(const QString &field);
    void clearInvalidMarks();
    void showWarning(const QString &title, const QString &text);

    Ui::DoctorEditDialog *ui;
    DoctorViewModel      *m_viewModel;
    Mode                  m_mode;
    int                   m_doctorId;
};

#endif // DOCTOREDITDIALOG_H
