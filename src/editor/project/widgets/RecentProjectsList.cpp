#include "RecentProjectsList.h"

#include <QMenu>

namespace RogueBuilder::Editor
{

RecentProjectsList::RecentProjectsList(QWidget *parent)
    : QListWidget(parent)
{
    setObjectName("RecentProjectLists");

    setSelectionMode(QAbstractItemView::SingleSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setContextMenuPolicy(Qt::CustomContextMenu);

    connect(this, &QListWidget::itemDoubleClicked, this, &RecentProjectsList::onItemDoubleClick);
    connect(this, &QWidget::customContextMenuRequested, this, &RecentProjectsList::showProjectContextMenu);
}

void RecentProjectsList::setProjects(const QList<ProjectInfo> &projects)
{
    clear();

    for(const ProjectInfo &project : projects)
    {
        auto *item = new QListWidgetItem(QStringLiteral("%1\%2").arg(project.name, project.rootPath));

        item->setData(Qt::UserRole, project.projectFilePath);
        item->setToolTip(project.projectFilePath);

        addItem(item);
    }
}

void RecentProjectsList::showProjectContextMenu(const QPoint &position)
{
    QListWidgetItem *item = itemAt(position);

    if(!item)
        return;

    QMenu menu(this);

    QAction *openAction = menu.addAction(QStringLiteral("Открыть проект"));
    QAction *removeAction = menu.addAction(QStringLiteral("Убрать из списка"));

    QAction *selectedAction = menu.exec(viewport()->mapToGlobal(position));

    const QString path = item->data(Qt::UserRole).toString();

    if(selectedAction == openAction)
        emit projectActivated(path);
    else if(selectedAction == removeAction)
        emit removeProjectRequested(path);
}

void RecentProjectsList::onItemDoubleClick(QListWidgetItem *item)
{
    if(!item)
        return;

    emit projectActivated(item->data(Qt::UserRole).toString());
}

}

