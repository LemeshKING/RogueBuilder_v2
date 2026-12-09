#ifndef PROJECTTASKRUNNABLE_H
#define PROJECTTASKRUNNABLE_H


#include <QRunnable>

#include <atomic>
#include <memory>

#include "ProjectTaskTypes.h"

namespace RogueBuilder::Editor {

class IProjectTask;
class ProjectTaskManager;

using ProjectTaskCancellationFlag = std::shared_ptr<std::atomic_bool>;

class ProjectTaskRunnable : public QRunnable
{
public:
    ProjectTaskRunnable(ProjectTaskManager *manager, ProjectTaskId id, QString name, std::unique_ptr<IProjectTask> task, ProjectTaskCancellationFlag cancellationFlag);
    ~ProjectTaskRunnable() override = default;

    void run() override;

private:
    ProjectTaskManager *_manager = nullptr;

    ProjectTaskId _id;

    QString _name;

    std::unique_ptr<IProjectTask> _task;

    ProjectTaskCancellationFlag _cancellationFlag;
};




}

#endif // PROJECTTASKRUNNABLE_H
