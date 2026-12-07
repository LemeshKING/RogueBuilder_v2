#include "ProjectManagerWindow.h"

#include "../ProjectService.h"
#include "../dialogs/NewProjectDialog.h"
#include "../widgets/ProjectActionsPanel.h"
#include "../widgets/ProjectHeader.h"
#include "../widgets/RecentProjectsPanel.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>

namespace RogueBuilder::Editor
{

ProjectManagerWindow::ProjectManagerWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setObjectName("ProjectManagerWindow");
    setWindowTitle(QStringLiteral("RogueBuilder Project Manager"));
    setAttribute(Qt::WA_StyledBackground, true);

    setMinimumSize(900, 600);
    resize(1100, 700);

    auto *root = new QWidget(this);
    root->setObjectName("ProjectManagerRoot");
    root->setAttribute(Qt::WA_StyledBackground, true);
    setCentralWidget(root);

    auto *rootLayout = new QVBoxLayout(root);

    rootLayout->setContentsMargins(34, 28, 34, 28);
    rootLayout->setSpacing(24);

    _header = new ProjectHeader(root);

    _actionsPanel = new ProjectActionsPanel(root);
    _recentProjectPanel = new RecentProjectsPanel(root);

    auto *contentLayout = new QHBoxLayout();

    contentLayout->setSpacing(20);

    _actionsPanel->setMinimumWidth(270);
    _actionsPanel->setMaximumWidth(330);

    contentLayout->addWidget(_actionsPanel);
    contentLayout->addWidget(_recentProjectPanel, 1);

    rootLayout->addWidget(_header);
    rootLayout->addLayout(contentLayout, 1);

    connect(_actionsPanel, &ProjectActionsPanel::newProjectRequested, this, &ProjectManagerWindow::createProject);
    connect(_actionsPanel, &ProjectActionsPanel::openProjectRequested, this, &ProjectManagerWindow::openProject);
    connect(_recentProjectPanel, &RecentProjectsPanel::projectActivated, this, &ProjectManagerWindow::openProjectFile);
    connect(_recentProjectPanel, &RecentProjectsPanel::removeProjectRequested, this, &ProjectManagerWindow::removeRecentProject);

    refreshRecentProjects();

}

void ProjectManagerWindow::createProject()
{
    NewProjectDialog dialog(this);

    if(dialog.exec() != QDialog::Accepted)
        return;

    ProjectInfo project;
    QString error;

    if(!ProjectService::createProject(dialog.projectLocation(), dialog.projectName(), dialog.projectDimension(), &project, &error))
    {
        QMessageBox::critical(
            this,
            QStringLiteral("Ошибка создания проекта"),
            error
        );

        return;
    }

    openProjectFile(project.projectFilePath);
}

void ProjectManagerWindow::openProject()
{
    const QString projectFilePath =
        QFileDialog::getOpenFileName(
            this,
            QStringLiteral("Открыть проект RogueBuilder"),
            QDir::homePath(),
            QStringLiteral("RogueBuilder Project (project.json)")
            );

    if (projectFilePath.isEmpty())
        return;

    openProjectFile(projectFilePath);
}

void ProjectManagerWindow::openProjectFile(
    const QString& path)
{
    ProjectInfo project;
    QString error;

    if (!ProjectService::loadProject(path, &project, &error))
    {
        QMessageBox::critical(
            this,
            QStringLiteral("Ошибка открытия проекта"),
            error
            );

        _recentProjectsStore.remove(path);
        refreshRecentProjects();

        return;
    }

    _recentProjectsStore.add(project.projectFilePath);

    refreshRecentProjects();

    emit projectOpened(project.projectFilePath);
}


void ProjectManagerWindow::refreshRecentProjects()
{
    const QStringList storedPaths = _recentProjectsStore.load();

    QList<ProjectInfo> projects;
    QStringList validPaths;

    for (const QString& path : storedPaths)
    {
        ProjectInfo project;

        if (ProjectService::loadProject(path, &project, nullptr))
        {
            projects.append(project);
            validPaths.append(project.projectFilePath);
        }
    }

    if (validPaths != storedPaths)
        _recentProjectsStore.save(validPaths);

    _recentProjectPanel->setProjects(projects);
}


void ProjectManagerWindow::removeRecentProject(
    const QString& path)
{
    _recentProjectsStore.remove(path);

    refreshRecentProjects();
}

}