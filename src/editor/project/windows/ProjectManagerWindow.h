#ifndef PROJECTMANAGERWINDOW_H
#define PROJECTMANAGERWINDOW_H

#include <QMainWindow>

#include "../RecentProjectsStore.h"

namespace RogueBuilder::Editor
{

class ProjectActionsPanel;
class ProjectHeader;
class RecentProjectsPanel;

class ProjectManagerWindow : public QMainWindow
{

    Q_OBJECT

public:
    ProjectManagerWindow(QWidget *parent = nullptr);

signals:
    void projectOpened(const QString &projectFilePath);

private:

    void createProject();
    void openProject();
    void openProjectFile(const QString &path);

    void refreshRecentProjects();
    void removeRecentProject(const QString &path);

    ProjectHeader *_header = nullptr;
    ProjectActionsPanel *_actionsPanel = nullptr;
    RecentProjectsPanel *_recentProjectPanel = nullptr;

    RecentProjectsStore _recentProjectsStore;
};


}
#endif // PROJECTMANAGERWINDOW_H
