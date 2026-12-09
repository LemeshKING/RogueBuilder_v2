#ifndef PROJECTTASKCONTEXT_H
#define PROJECTTASKCONTEXT_H

#include "ProjectTaskTypes.h"
#include "IProjectOperationProgress.h"

#include <atomic>
#include <chrono>
#include <memory>

namespace RogueBuilder::Editor {

class ProjectTaskManager;
class ProjectTaskRunnable;

class ProjectTaskContext : public IProjectOperationProgress
{
public:

    [[nodiscard]]
    bool isCancellationRequested() const noexcept override;

    void reportProgress(int percentage, const QString &message = {}) override;

    void throwIfCancellationRequsted() const;

private:

    using CancellationFlag = std::shared_ptr<std::atomic_bool>;

    ProjectTaskContext(ProjectTaskManager *manager, ProjectTaskId id, CancellationFlag cancellationFlag);

    friend class ProjectTaskRunnable;

    ProjectTaskManager *_manager = nullptr;

    ProjectTaskId _id;

    CancellationFlag _cancellationFlag;

    QString _lastMessage;

    int _lastPercentage = -1;

    std::chrono::steady_clock::time_point _lastProgressReport;
};

}


#endif // PROJECTTASKCONTEXT_H
