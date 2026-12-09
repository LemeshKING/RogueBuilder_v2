#ifndef PROJECTTASKEVENT_H
#define PROJECTTASKEVENT_H

#include "ProjectTaskTypes.h"

#include <QEvent>
#include <QString>

#include <utility>

namespace RogueBuilder::Editor {

class ProjectTaskEvent : public QEvent
{
public:

    enum class Kind : quint8
    {
        Started,
        Progress,
        Finished
    };

    static QEvent::Type registeredType()
    {
        static const auto type = static_cast<QEvent::Type>(QEvent::registerEventType());

        return type;
    }

    ProjectTaskEvent(Kind kind, ProjectTaskId id, QString name = {}, int percentage = 0, QString message = {}, ProjectTaskResult result = {})
        : QEvent(registeredType()),
        _kind(kind),
        _id(std::move(id)),
        _name(std::move(name)),
        _percentage(percentage),
        _message(std::move(message)),
        _result(std::move(result))
    {
        qDebug() << "Event created";
        qDebug() << "Event: " << _message;
        qDebug() << "Event1: " << message;
    }

    [[nodiscard]]
    Kind kind() const noexcept
    {
        return _kind;
    }

    [[nodiscard]]
    const ProjectTaskId &id() const noexcept
    {
        return _id;
    }

    [[nodiscard]]
    const QString &name() const noexcept
    {
        return _name;
    }

    [[nodiscard]]
    int percentage() const noexcept
    {
        return _percentage;
    }

    [[nodiscard]]
    const QString &message() const noexcept
    {
        return _message;
    }

    [[nodiscard]]
    const ProjectTaskResult &result() const noexcept
    {
        return _result;
    }


    Kind _kind;

    ProjectTaskId _id;

    QString _name;

    int _percentage = 0;

    QString _message;

    ProjectTaskResult _result;
};

}

#endif // PROJECTTASKEVENT_H
