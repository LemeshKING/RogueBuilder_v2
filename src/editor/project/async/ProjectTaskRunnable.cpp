#include "ProjectTaskRunnable.h"

#include "IProjectTask.h"
#include "ProjectTaskContext.h"
#include "ProjectTaskManager.h"
#include "TaskException.h"

#include <exception>
#include <utility>

namespace RogueBuilder::Editor {

ProjectTaskRunnable::ProjectTaskRunnable(ProjectTaskManager *manager, ProjectTaskId id, QString name, std::unique_ptr<IProjectTask> task, ProjectTaskCancellationFlag cancellationFlag)
    : _manager(manager),
    _id(std::move(id)),
    _name(std::move(name)),
    _task(std::move(task)),
    _cancellationFlag(std::move(cancellationFlag))
{
    setAutoDelete(true);
}

void ProjectTaskRunnable::run()
{
    _manager->postTaskStarted(_id, _name);

    ProjectTaskResult result;

    result.id = _id;
    result.name = _name;

    try
    {
        if(_cancellationFlag->load(std::memory_order_acquire))
        {
            throw TaskCancelledException();
        }


        ProjectTaskContext context(_manager, _id, _cancellationFlag);

        const ProjectTaskOutput output = _task->execute(context);

        result.status = output.status;
        result.value = output.value;
        result.error = output.error;
    } catch (const TaskCancelledException &exception)
    {

        result.status = ProjectTaskStatus::Cancelled;
        result.error = exception.message();

    }
    catch (const TaskException &exception)
    {
        result.status = ProjectTaskStatus::Failed;
        result.error = exception.message();
    }
    catch (const std::exception &exception)
    {
        result.status = ProjectTaskStatus::Failed;
        result.error = QString::fromUtf8(exception.what());
    }
    catch(...)
    {
        result.status = ProjectTaskStatus::Failed;
        result.error = QStringLiteral("Unknown exception");
    }

    _manager->postTaskFinished(std::move(result));
}

}


