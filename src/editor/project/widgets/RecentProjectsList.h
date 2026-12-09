#ifndef RECENTPROJECTSLIST_H
#define RECENTPROJECTSLIST_H

#include <QListWidget>
#include "../ProjectInfo.h"

namespace RogueBuilder::Editor
{

class RecentProjectsList : public QListWidget
{

    Q_OBJECT

public:
    RecentProjectsList(QWidget *parent = nullptr);

    void setProjects(const QList<ProjectInfo>& projects);

signals:
    void projectActivated(const QString &projecFilePath);
    void removeProjectRequested(const QString &projectFilePath);

private slots:
    void onItemDoubleClick(QListWidgetItem *item);
    void onCurrentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);

private:
    void showProjectContextMenu(const QPoint &possition);
};

}
#endif // RECENTPROJECTSLIST_H
