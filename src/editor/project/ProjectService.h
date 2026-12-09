#ifndef PROJECTSERVICE_H
#define PROJECTSERVICE_H

#include "ProjectInfo.h"
#include "async/IProjectOperationProgress.h"

#include <QString>


namespace RogueBuilder::Editor {

class ProjectService
{
public:

    static constexpr int CurrentFormatVersion = 1;

    static constexpr const char* EngineVersion = "0.1.0";

    static bool isVaildProjectName(const QString &name, QString *error = nullptr);
    static bool createProject(const QString &location, const QString &name, const QString &dimension, ProjectInfo *result, QString *error, IProjectOperationProgress *progress = nullptr);
    static bool loadProject(const QString &projectFilePath, ProjectInfo *result, QString *error);

private:
    static bool isSafeRelativePath(const QString &path);
};

}

#endif // PROJECTSERVICE_H
