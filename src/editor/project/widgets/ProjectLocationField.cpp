#include "ProjectLocationField.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>

namespace RogueBuilder::Editor
{

ProjectLocationField::ProjectLocationField(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("ProjectLocationField");

    auto *layout = new QHBoxLayout(this);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    _pathInput = new QLineEdit(this);

    _pathInput->setPlaceholderText(QStringLiteral("Папка для проектов"));

    auto *browserButton = new QPushButton(QStringLiteral("Обзор..."));

    browserButton->setObjectName("SecondaryButton");

    layout->addWidget(_pathInput, 1);
    layout->addWidget(browserButton);

    connect(_pathInput, &QLineEdit::textChanged, this, &ProjectLocationField::pathChanged);
    connect(browserButton, &QPushButton::clicked, this, &ProjectLocationField::browse);
}

QString ProjectLocationField::path() const
{
    return _pathInput->text().trimmed();
}

void ProjectLocationField::setPath(const QString &path)
{
    _pathInput->setText(path);
}

void ProjectLocationField::browse()
{
    const QString selectedPath = QFileDialog::getExistingDirectory(
        this,
        QStringLiteral("Расположение проекта"),
        path()
    );

    if(!selectedPath.isEmpty())
        setPath(selectedPath);
}

}