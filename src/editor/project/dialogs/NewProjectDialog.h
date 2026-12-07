#ifndef NEWPROJECTDIALOG_H
#define NEWPROJECTDIALOG_H

#include <QDialog>

namespace RogueBuilder::Editor
{

class NewProjectForm;

class NewProjectDialog : public QDialog
{

    Q_OBJECT

public:
    NewProjectDialog(QWidget *parent = nullptr);

    QString projectName() const;
    QString projectLocation() const;
    QString projectDimension() const;

private slots:
    void onAcceptCreation();
private:

    void validateForm();

    NewProjectForm *_form = nullptr;
    QLabel *_errorLabel = nullptr;
    QPushButton *_createButton = nullptr;
};

}

#endif // NEWPROJECTDIALOG_H
