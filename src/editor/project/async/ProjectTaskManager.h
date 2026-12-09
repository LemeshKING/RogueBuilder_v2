#ifndef PROJECTTASKMANAGER_H
#define PROJECTTASKMANAGER_H

#include "ProjectTaskTypes.h"

#include <QObject>
#include <QHash>
#include <QThreadPool>

#include <atomic>
#include <functional>
#include <memory>

namespace RogueBuilder::Editor
{

class IProjectTask;
class ProjectTaskContext;
class ProjectTaskRunnable;
class ProjectTaskEvent;

class ProjectTaskManager : public QObject
{

    Q_OBJECT

public:

    ProjectTaskManager(QObject *parent = nullptr);

    ~ProjectTaskManager() override;

    ProjectTaskId startTask(std::unique_ptr<IProjectTask> task, int priority = 0);

    bool cancelTask(const ProjectTaskId &id);

    void cancelAll();

    [[nodiscard]]
    int activeTaskCount() const;

    [[nodiscard]]
    int activeThreadCount() const;

    [[nodiscard]]
    int maxThreadCount() const;

    void setMaxThreadCount(int count);

signals:

    void taskStarted(const QUuid &id, const QString &name);

    void taskProgressChanged(const QUuid &id, int percentage, const QString &message);

    void taskFinished(const ProjectTaskResult &result);

protected:

    bool event(QEvent *event) override;

private:

    friend class ProjectTaskRunnable;
    friend class ProjectTaskContext;

    using CancellationFlag = std::shared_ptr<std::atomic_bool>;

    struct TaskRecord
    {
        QString name;

        CancellationFlag cancellationFlag;
    };

    void postTaskStarted(const ProjectTaskId &id, const QString &name);
    void postTaskProgress(const ProjectTaskId &id, int percentage, const QString &message);
    void postTaskFinished(ProjectTaskResult result);

private:

    QThreadPool _threadPool;

    QHash<ProjectTaskId, TaskRecord> _tasks;
};

}
#endif // PROJECTTASKMANAGER_H
