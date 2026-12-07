#include "RecentProjectsPanel.h"
#include "RecentProjectsList.h"

#include <QLabel>
#include <QVBoxLayout>


namespace RogueBuilder::Editor
{

RecentProjectsPanel::RecentProjectsPanel(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("RecentProjectsPanel");
    setAttribute(Qt::WA_StyledBackground, true);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(14);

    auto *title = new QLabel(QStringLiteral("Последние проекты"));

    title->setObjectName("ProjectSectionTitle");

    _emptyState = new QLabel(QStringLiteral("Здесь появятся проекты, которые вы открывали"));

    _emptyState->setObjectName("EmptyState");
    _emptyState->setAlignment(Qt::AlignCenter);
    _emptyState->setWordWrap(true);

    _projectList = new RecentProjectsList(this);

    layout->addWidget(title);
    layout->addWidget(_emptyState, 1);
    layout->addWidget(_projectList, 1);

    connect(_projectList, &RecentProjectsList::projectActivated, this, &RecentProjectsPanel::projectActivated);
    connect(_projectList, &RecentProjectsList::removeProjectRequested, this, &RecentProjectsPanel::removeProjectRequested);

    setProjects({});


}

void RecentProjectsPanel::setProjects(const QList<ProjectInfo> &projects)
{
    _projectList->setProjects(projects);

    const bool empty = projects.isEmpty();

    _emptyState->setVisible(empty);
    _projectList->setVisible(!empty);
}

}