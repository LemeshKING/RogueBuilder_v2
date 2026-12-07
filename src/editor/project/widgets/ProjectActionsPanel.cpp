#include "ProjectActionsPanel.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace RogueBuilder::Editor
{

ProjectActionsPanel::ProjectActionsPanel(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("ProjectActionsPanel");
    setAttribute(Qt::WA_StyledBackground, true);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(14);

    auto *title = new QLabel(QStringLiteral("Начало работы"));

    title->setObjectName("ProjectSectionTitle");

    auto *newProjectButton = new QPushButton(QStringLiteral("Создать новый проект"));

    newProjectButton->setObjectName("PrimaryButton");
    newProjectButton->setMinimumHeight(44);

    auto *openProjectButton = new QPushButton(QStringLiteral("Открыть проект"));

    openProjectButton->setObjectName("SecondaryButton");
    openProjectButton->setMinimumHeight(44);

    auto *description = new QLabel(QStringLiteral("Создайте новый проект или продолжите работу с существующим"));

    description->setObjectName("MutedText");
    description->setWordWrap(true);

    layout->addWidget(title);
    layout->addSpacing(8);
    layout->addWidget(newProjectButton);
    layout->addWidget(openProjectButton);
    layout->addSpacing(8);
    layout->addWidget(description);
    layout->addStretch();

    connect(newProjectButton, &QPushButton::clicked, this, &ProjectActionsPanel::newProjectRequested);
    connect(openProjectButton, &QPushButton::clicked, this, &ProjectActionsPanel::openProjectRequested);

}

}