#include "NewProjectDialog.h"

#include "../widgets/NewProjectForm.h"

#include <QDialogButtonBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace RogueBuilder::Editor
{

NewProjectDialog::NewProjectDialog(QWidget *parent)
    : QDialog(parent)
{
    setObjectName("NewProjectDialog");
    setAttribute(Qt::WA_StyledBackground, true);

    setWindowTitle(QStringLiteral("Создать проект"));
    setMinimumWidth(540);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(26, 24, 26, 24);
    layout->setSpacing(18);

    auto *title = new QLabel(QStringLiteral("Новый проект"), this);

    title->setObjectName("DialogTitle");

    auto *subtitle = new QLabel(QStringLiteral("Настройте основные параметры нового проекта"), this);

    subtitle->setObjectName("DialogSubtitle");
    subtitle->setWordWrap(true);

    _form = new NewProjectForm(this);

    _errorLabel = new QLabel(this);
    _errorLabel->setObjectName("ErrorLabel");
    _errorLabel->setWordWrap(true);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel | QDialogButtonBox::Ok, this);

    _createButton = buttons->button(QDialogButtonBox::Ok);
    _createButton->setText(QStringLiteral("Создать проект"));

    _createButton->setObjectName("PrimaryButton");

    buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));

    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addWidget(_form);
    layout->addWidget(_errorLabel);
    layout->addWidget(buttons);

    connect(_form, &NewProjectForm::formChanged, this, &NewProjectDialog::validateForm);
    connect(_createButton, &QPushButton::clicked, this, &NewProjectDialog::onAcceptCreation);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    validateForm();

}

void NewProjectDialog::onAcceptCreation()
{
    QString error;

    if(!_form->validate(&error))
    {
        _errorLabel->setText(error);
        return;
    }
    accept();
}

QString NewProjectDialog::projectName() const
{
    return _form->projectName();
}

QString NewProjectDialog::projectLocation() const
{
    return _form->projectLocation();
}

QString NewProjectDialog::projectDimension() const
{
    return _form->projectDimension();
}

void NewProjectDialog::validateForm()
{
    QString error;

    const bool valid = _form->validate(&error);

    _createButton->setEnabled(valid);
    _errorLabel->setText(valid ? QString() : error);
}

}