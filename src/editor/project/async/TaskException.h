#ifndef TASKEXCEPTION_H
#define TASKEXCEPTION_H

#include <QString>

#include <stdexcept>
#include <utility>

namespace RogueBuilder::Editor
{
enum class TaskErrorCode
{
    Unknown,
    Validation,
    FileSystem,
    InvalidProject,
    UnssuppotedVersion,
    ResourceImport,
    Internal,
    Cancelled
};

class TaskException : public std::runtime_error
{
public:
    TaskException(QString message, TaskErrorCode code = TaskErrorCode::Unknown)
        :   std::runtime_error(message.toUtf8().toStdString()),
        _message(std::move(message)),
        _code(code)
    {
    }

    [[nodiscard]]
    const QString &message() const noexcept
    {
        return _message;
    }

    [[nodiscard]]
    TaskErrorCode code() const noexcept
    {
        return _code;
    }

private:
    QString _message;
    TaskErrorCode _code;
};

class TaskCancelledException : public TaskException
{
public:
    TaskCancelledException()
        : TaskException(QStringLiteral("Operation cancelled"), TaskErrorCode::Cancelled)
    {}

};
}

#endif // TASKEXCEPTION_H
