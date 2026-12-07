#ifndef RECENTPROJECTSPANEL_H
#define RECENTPROJECTSPANEL_H

#include <QWidget>
#include <QLabel>
#include "../ProjectInfo.h"

class QLabel;

namespace RogueBuilder::Editor
{
class RecentProjectsList;

class RecentProjectsPanel : public QWidget
{

    Q_OBJECT

public:
    RecentProjectsPanel(QWidget *parent = nullptr);

    void setProjects(const QList<ProjectInfo> &projects);

signals:
    void projectActivated(const QString &projectFilePath);
    void removeProjectRequested(const QString &projectFilePath);

private:
    RecentProjectsList *_projectList = nullptr;
    QLabel *_emptyState = nullptr;
};

}
#endif // RECENTPROJECTSPANEL_H
