#include "CreateProjectTask.h"

#include "../ProjectTaskContext.h"
#include "../TaskException.h"
#include "../../ProjectService.h"

#include <QVariant>

#include <utility>
#include <thread>

namespace RogueBuilder::Editor {

CreateProjectTask::CreateProjectTask(QString location, QString name, QString dimension)
    : _location(std::move(location)),
    _projectName(std::move(name)),
    _dimension(std::move(dimension))

{
}

QString CreateProjectTask::name() const
{
    return QStringLiteral("Create Project");
}

ProjectTaskOutput CreateProjectTask::execute(ProjectTaskContext &context)
{
    context.throwIfCancellationRequsted();

    context.reportProgress(10, QStringLiteral("Preparing project..."));

    context.throwIfCancellationRequsted();

    std::this_thread::sleep_for(std::chrono::seconds(1));

    context.throwIfCancellationRequsted();

    ProjectInfo project;
    QString error;

    const bool success = ProjectService::createProject(_location, _projectName, _dimension, &project, &error, &context);



    if(!success)
    {
        context.throwIfCancellationRequsted();
        throw TaskException(error, TaskErrorCode::FileSystem);
    }

    context.reportProgress(100, QStringLiteral("Project created."));

    return ProjectTaskOutput::success(QVariant::fromValue(project));

}

}


