#include "NewProjectForm.h"

#include "ProjectLocationField.h"
#include "../ProjectService.h"

#include <QComboBox>
#include <QDir>
#include <QFileInfo>
#include <QFormLayout>
#include <QLineEdit>
#include <QStandardPaths>

namespace RogueBuilder::Editor
{

NewProjectForm::NewProjectForm(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("NewProjectForm");
    setAttribute(Qt::WA_StyledBackground, true);

    auto *layout = new QFormLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);
    layout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);

    _nameInput = new QLineEdit(this);

    _nameInput->setPlaceholderText(QStringLiteral("Например, MyFirstGame"));

    _locationInput = new ProjectLocationField(this);

    const QString defaultLocation = QDir::home().filePath("RogueBuilderProjects");

    QDir().mkpath(defaultLocation);

    _locationInput->setPath(defaultLocation);

    _dimensionInput = new QComboBox(this);

    _dimensionInput->addItem("2D", "2D");
    _dimensionInput->addItem("2.5D", "2.5D");
    _dimensionInput->addItem("3D", "3D");

    layout->addRow(QStringLiteral("Название проекта"), _nameInput);
    layout->addRow(QStringLiteral("Расположение"), _locationInput);
    layout->addRow(QStringLiteral("Тип проекта"), _dimensionInput);

    connect(_nameInput, &QLineEdit::textChanged, this, &NewProjectForm::formChanged);
    connect(_locationInput, &ProjectLocationField::pathChanged, this, &NewProjectForm::formChanged);
    connect(_dimensionInput, qOverload<int>(&QComboBox::currentIndexChanged), this, &NewProjectForm::formChanged);


}

QString NewProjectForm::projectName() const
{
    return _nameInput->text().trimmed();
}


QString NewProjectForm::projectLocation() const
{
    return QDir(_locationInput->path()).absolutePath();
}


QString NewProjectForm::projectDimension() const
{
    return _dimensionInput->currentData().toString();
}


bool NewProjectForm::validate(QString* error) const
{
    qDebug() << "start validete";
    if (!ProjectService::isVaildProjectName(projectName(), error))
    {
        qDebug() << "projectName not valid";
        return false;
    }

    const QFileInfo locationInfo(projectLocation());

    if (!locationInfo.exists() ||
        !locationInfo.isDir() ||
        !locationInfo.isWritable())
    {
        if (error)
            *error = QStringLiteral(
                "Папка расположения не существует или недоступна для записи."
                );
        qDebug() << "Папка расположения не существует или недоступна для записи";
        return false;
    }

    const QString targetPath =
        QDir(projectLocation()).filePath(projectName());

    if (QFileInfo::exists(targetPath))
    {
        if (error)
            *error = QStringLiteral(
                "Проект с таким названием уже существует."
                );
        qDebug() << "Папка расположения не существует или недоступна для записи";
        return false;
    }

    qDebug() << "end valid";
    return true;
}

}

