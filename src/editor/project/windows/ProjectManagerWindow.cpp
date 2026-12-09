#include "ProjectManagerWindow.h"


#include "../async/ProjectTaskManager.h"
#include "../async/tasks/CreateProjectTask.h"
#include "../ProjectService.h"
#include "../dialogs/NewProjectDialog.h"
#include "../widgets/ProjectActionsPanel.h"
#include "../widgets/ProjectHeader.h"
#include "../widgets/RecentProjectsPanel.h"
#include "../widgets/ProjectTaskProgressDialog.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>
#include <QStatusBar>

namespace RogueBuilder::Editor
{

ProjectManagerWindow::ProjectManagerWindow(ProjectTaskManager &taskManager, QWidget *parent)
    : QMainWindow(parent),
    _taskManager(taskManager)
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
    connect(&_taskManager, &ProjectTaskManager::taskProgressChanged, this, &ProjectManagerWindow::onTaskProgressChanged);
    connect(&_taskManager, &ProjectTaskManager::taskFinished, this, &ProjectManagerWindow::onTaskFinished);


    refreshRecentProjects();

}

void ProjectManagerWindow::createProject()
{
    NewProjectDialog dialog(this);

    if(dialog.exec() != QDialog::Accepted)
        return;

    ProjectInfo project;
    QString error;

    _progressDialog = new ProjectTaskProgressDialog(QStringLiteral("Создание проекта"), this);

    connect(_progressDialog, &ProjectTaskProgressDialog::cancelRequested, this, &ProjectManagerWindow::cancelCurrentTask);

    _progressDialog->setProgress(0, QStringLiteral("Подготовка..."));

    _progressDialog->show();

    auto task = std::make_unique<CreateProjectTask>(dialog.projectLocation(), dialog.projectName(), dialog.projectDimension());

    _currentTaskId = _taskManager.startTask(std::move(task));

    if(_currentTaskId.isNull())
    {
        closeProgressDialog();

        QMessageBox::critical(this, QStringLiteral("Ошибка"), QStringLiteral("Не удалось запустить создание проекта"));
    }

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

void ProjectManagerWindow::onTaskProgressChanged(const QUuid &id, int percentage, const QString &message)
{
    if(id != _currentTaskId)
        return;

    if(!_progressDialog)
        return;

    _progressDialog->setProgress(percentage, message);
}

void ProjectManagerWindow::onTaskFinished(const ProjectTaskResult &result)
{
    if(result.id != _currentTaskId)
        return;

    _currentTaskId = QUuid();

    closeProgressDialog();

    if(result.status == ProjectTaskStatus::Cancelled)
    {
        statusBar()->showMessage(QStringLiteral("Создание проекта отменено"), 5000);
        return;
    }

    if(result.status == ProjectTaskStatus::Failed)
    {
        QMessageBox::critical(this, QStringLiteral("Ошибка"), QStringLiteral("Задача вернула некорректный результат"));
        return;
    }

    const ProjectInfo project = result.value.value<ProjectInfo>();

    openProjectFile(project.projectFilePath);
}

void ProjectManagerWindow::cancelCurrentTask()
{
    if(_currentTaskId.isNull())
        return;

    const bool cancellationRequested = _taskManager.cancelTask(_currentTaskId);

    if (!cancellationRequested)
    {
        qWarning() << "Unable to cancel task:"
                   << _currentTaskId;
    }
}

void ProjectManagerWindow::closeProgressDialog()
{
    if(!_progressDialog)
        return;

    _progressDialog->close();
    _progressDialog->deleteLater();

    _progressDialog = nullptr;
}
}