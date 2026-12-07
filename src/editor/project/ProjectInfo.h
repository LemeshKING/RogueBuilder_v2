#ifndef PROJECTINFO_H
#define PROJECTINFO_H

#include <QString>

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

#endif // PROJECTINFO_H
