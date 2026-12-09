#include "ProjectTaskContext.h"

#include "ProjectTaskManager.h"
#include "TaskException.h"

#include <algorithm>
#include <utility>

namespace RogueBuilder::Editor
{

ProjectTaskContext::ProjectTaskContext(ProjectTaskManager *manager, ProjectTaskId id, CancellationFlag cancellationFlag)
    : _manager(manager),
    _id(std::move(id)),
    _cancellationFlag(std::move(cancellationFlag))
{
}

bool ProjectTaskContext::isCancellationRequested() const noexcept
{
    return _cancellationFlag->load(std::memory_order_acquire);
}

void ProjectTaskContext::reportProgress(int percentage, const QString &message)
{
    qDebug() << message;

    if(isCancellationRequested())
        return;

    percentage = std::clamp(percentage, 0, 100);

    const auto now = std::chrono::steady_clock::now();
    const auto elapsed = now - _lastProgressReport;

    if(percentage == _lastPercentage && message == _lastMessage && elapsed < std::chrono::milliseconds(100))
        return;

    _lastPercentage = percentage;
    _lastMessage = message;
    _lastProgressReport = now;

    _manager->postTaskProgress(_id, percentage, message);
}

void ProjectTaskContext::throwIfCancellationRequsted() const
{
    if(isCancellationRequested())
        throw TaskCancelledException();
}

}