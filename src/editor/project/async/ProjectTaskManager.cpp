#include "ProjectTaskManager.h"

#include "IProjectTask.h"
#include "ProjectTaskEvent.h"
#include "ProjectTaskRunnable.h"

#include <QCoreApplication>
#include <QEvent>
#include <QThread>
#include <QtGlobal>

#include <algorithm>
#include <utility>



namespace RogueBuilder::Editor {

ProjectTaskManager::ProjectTaskManager(QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<ProjectTaskStatus>();
    qRegisterMetaType<ProjectTaskResult>();

    _threadPool.setExpiryTimeout(30000);
}

ProjectTaskManager::~ProjectTaskManager()
{
    cancelAll();

    _threadPool.waitForDone();
}

ProjectTaskId ProjectTaskManager::startTask(std::unique_ptr<IProjectTask> task, int priority)
{
    Q_ASSERT(QThread::currentThread() == thread());

    if(!task)
        return {};

    QString taskName = task->name().trimmed();

    if(taskName.isEmpty())
        taskName = QStringLiteral("Unnamed Project Task");

    const ProjectTaskId id = QUuid::createUuid();

    const auto cancellationFlag = std::make_shared<std::atomic_bool>(false);

    TaskRecord record;

    record.name = taskName;
    record.cancellationFlag = cancellationFlag;

    _tasks.insert(id, record);

    auto runnable = new ProjectTaskRunnable(this, id, std::move(taskName), std::move(task), cancellationFlag);

    _threadPool.start(runnable, priority);

    return id;
}

bool ProjectTaskManager::cancelTask(const ProjectTaskId &id)
{
    Q_ASSERT(QThread::currentThread() == thread());

    const auto it = _tasks.find(id);

    if(it == _tasks.end())
        return false;

    it->cancellationFlag->store(true, std::memory_order_release);

    return true;
}

void ProjectTaskManager::cancelAll()
{
    Q_ASSERT(QThread::currentThread() == thread());

    for(auto it = _tasks.begin(); it != _tasks.end(); it++)
        it->cancellationFlag->store(true, std::memory_order_release);

}

int ProjectTaskManager::activeTaskCount() const
{
    Q_ASSERT(QThread::currentThread() == thread());

    return _tasks.size();
}

int ProjectTaskManager::activeThreadCount() const
{
    return _threadPool.activeThreadCount();
}

int ProjectTaskManager::maxThreadCount() const
{
    return _threadPool.maxThreadCount();
}

void ProjectTaskManager::setMaxThreadCount(int count)
{
    Q_ASSERT(QThread::currentThread() == thread());

    _threadPool.setMaxThreadCount(std::max(1, count));
}

void ProjectTaskManager::postTaskStarted(const ProjectTaskId &id, const QString &name)
{
    QCoreApplication::postEvent(this, new ProjectTaskEvent(ProjectTaskEvent::Kind::Started, id, name));
}

void ProjectTaskManager::postTaskProgress(const ProjectTaskId &id, int percentage, const QString &message)
{
    qDebug() << "post progress start";
    qDebug() << "post progress" << message;
    QCoreApplication::postEvent(this, new ProjectTaskEvent(ProjectTaskEvent::Kind::Progress, id, {}, percentage, message));
}

void ProjectTaskManager::postTaskFinished(ProjectTaskResult result)
{
    QCoreApplication::postEvent(this, new ProjectTaskEvent(ProjectTaskEvent::Kind::Finished, result.id, {}, 0, {}, std::move(result)));
}

bool ProjectTaskManager::event(QEvent *event)
{
    if(event->type() != ProjectTaskEvent::registeredType())
        return QObject::event(event);

    const auto *taskEvent = static_cast<const ProjectTaskEvent*>(event);

    const ProjectTaskId &id = taskEvent->id();

    switch (taskEvent->kind())
    {
        case ProjectTaskEvent::Kind::Started:
        {
            if(!_tasks.contains(id))
                break;

            emit taskStarted(id, taskEvent->name());

            break;
        }
        case ProjectTaskEvent::Kind::Progress:
        {
            if(!_tasks.contains(id))
                break;

            const auto it = _tasks.constFind(id);

            if(it->cancellationFlag->load(std::memory_order_acquire))
                break;
            qDebug() << "taskManager progress change emit" << taskEvent->message();
            emit taskProgressChanged(id, taskEvent->percentage(), taskEvent->message());

            break;
        }

        case ProjectTaskEvent::Kind::Finished:
        {
            if(!_tasks.contains(id))
                break;

            const ProjectTaskResult result = taskEvent->result();
            _tasks.remove(id);

            emit taskFinished(result);
            break;
        }
    }

    return true;
}
}


