#include "RecentProjectsStore.h"

#include <QFileInfo>
#include <QSettings>

namespace RogueBuilder::Editor
{

QStringList RecentProjectsStore::load() const
{
    QSettings settings;

    return settings.value("projects/recent").toStringList();
}

void RecentProjectsStore::add(const QString &projectFilePath)
{
    const QString path = QFileInfo(projectFilePath).absoluteFilePath();

    QStringList projects = load();

    projects.removeAll(path);
    projects.prepend(path);

    while(projects.size() > MaximunmProjects)
        projects.removeLast();

    save(projects);
}

void RecentProjectsStore::remove(const QString &projectFilePath)
{
    QStringList projects = load();

    projects.removeAll(QFileInfo(projectFilePath).absoluteFilePath());

    save(projects);
}

void RecentProjectsStore::save(const QStringList &projectPaths) const
{
    QSettings settings;

    settings.setValue("projects/recent", projectPaths);
    settings.sync();
}

}
