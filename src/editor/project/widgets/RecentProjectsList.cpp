#include "RecentProjectsList.h"

#include <QMenu>

#include "RecentProjectItemWidget.h"

namespace RogueBuilder::Editor
{

RecentProjectsList::RecentProjectsList(QWidget *parent)
    : QListWidget(parent)
{
    setObjectName("RecentProjectLists");

    setSelectionMode(QAbstractItemView::SingleSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setContextMenuPolicy(Qt::CustomContextMenu);

    setSpacing(6);
    setUniformItemSizes(true);

    connect(this, &QListWidget::itemDoubleClicked, this, &RecentProjectsList::onItemDoubleClick);
    connect(this, &QListWidget::currentItemChanged, this, &RecentProjectsList::onCurrentItemChanged);
    connect(this, &QWidget::customContextMenuRequested, this, &RecentProjectsList::showProjectContextMenu);
}

void RecentProjectsList::setProjects(const QList<ProjectInfo> &projects)
{
    clear();

    for(const ProjectInfo &project : projects)
    {
        auto *item = new QListWidgetItem();
        item->setData(Qt::UserRole, project.projectFilePath);
        item->setToolTip(project.projectFilePath);

        addItem(item);

        auto *widget = new RecentProjectItemWidget(project, this);

        item->setSizeHint(widget->sizeHint());
        setItemWidget(item, widget);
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

void RecentProjectsList::onCurrentItemChanged(QListWidgetItem *current, QListWidgetItem *previous)
{
    if(previous)
    {
        auto *widget = static_cast<RecentProjectItemWidget*>(itemWidget(previous));
        if(widget)
            widget->setSelected(false);
    }

    if(current)
    {
        auto *widget = static_cast<RecentProjectItemWidget*>(itemWidget(current));
        if(widget)
            widget->setSelected(true);
    }
}

}

