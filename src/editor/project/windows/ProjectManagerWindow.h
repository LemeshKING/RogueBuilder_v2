#ifndef PROJECTMANAGERWINDOW_H
#define PROJECTMANAGERWINDOW_H

#include <QMainWindow>

#include "../RecentProjectsStore.h"
#include "../async/ProjectTaskTypes.h"

class QProgressDialog;

namespace RogueBuilder::Editor
{

class ProjectTaskManager;
class ProjectActionsPanel;
class ProjectHeader;
class RecentProjectsPanel;
class ProjectTaskProgressDialog;


class ProjectManagerWindow : public QMainWindow
{

    Q_OBJECT

public:
    ProjectManagerWindow(ProjectTaskManager &taskManager, QWidget *parent = nullptr);

signals:
    void projectOpened(const QString &projectFilePath);

private slots:

    void onTaskProgressChanged(const QUuid &id, int percentage, const QString &message);
    void onTaskFinished(const ProjectTaskResult &result);
    void cancelCurrentTask();

private:

    void createProject();
    void openProject();
    void openProjectFile(const QString &path);

    void refreshRecentProjects();
    void removeRecentProject(const QString &path);

    void closeProgressDialog();

    ProjectTaskManager &_taskManager;
    ProjectTaskId _currentTaskId;

    ProjectTaskProgressDialog *_progressDialog = nullptr;
    ProjectHeader *_header = nullptr;
    ProjectActionsPanel *_actionsPanel = nullptr;
    RecentProjectsPanel *_recentProjectPanel = nullptr;

    RecentProjectsStore _recentProjectsStore;
};


}
#endif // PROJECTMANAGERWINDOW_H
