#ifndef NEWPROJECTFORM_H
#define NEWPROJECTFORM_H

#include <QWidget>

class QLineEdit;
class QComboBox;

namespace RogueBuilder::Editor
{

class ProjectLocationField;

class NewProjectForm : public QWidget
{

    Q_OBJECT

public:
    NewProjectForm(QWidget *parent = nullptr);

    QString projectName() const;
    QString projectLocation() const;
    QString projectDimension() const;

    bool validate(QString *error = nullptr) const;

signals:
    void formChanged();

private:
    QLineEdit *_nameInput = nullptr;
    ProjectLocationField *_locationInput = nullptr;
    QComboBox *_dimensionInput = nullptr;
};

}
#endif // NEWPROJECTFORM_H
