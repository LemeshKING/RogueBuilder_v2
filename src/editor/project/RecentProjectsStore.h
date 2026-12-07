#ifndef RECENTPROJECTSSTORE_H
#define RECENTPROJECTSSTORE_H

#include <QString>
#include <QStringList>

namespace RogueBuilder::Editor {

class RecentProjectsStore
{
public:

    static constexpr int MaximunmProjects = 12;

    QStringList load() const;

    void add(const QString &projectFilePath);
    void remove(const QString &projectFilePath);
    void save(const QStringList &projectPaths) const;

};

}
#endif // RECENTPROJECTSSTORE_H
