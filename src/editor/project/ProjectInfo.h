#ifndef PROJECTINFO_H
#define PROJECTINFO_H

#include <QString>
#include <QMetaType>

namespace RogueBuilder::Editor
{

struct ProjectInfo
{
    QString name;
    QString projectFilePath;
    QString rootPath;
    QString dimension;
    QString engineVersion;
};

}

Q_DECLARE_METATYPE(RogueBuilder::Editor::ProjectInfo)

#endif // PROJECTINFO_H
