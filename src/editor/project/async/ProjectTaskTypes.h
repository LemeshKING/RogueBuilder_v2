#ifndef PROJECTTASKTYPES_H
#define PROJECTTASKTYPES_H

#include <QMetaType>
#include <QString>
#include <QUuid>
#include <QVariant>

#include <utility>

namespace RogueBuilder::Editor {

using ProjectTaskId = QUuid;

enum class ProjectTaskStatus : quint8
{
    Succeeded,
    Failed,
    Cancelled
};

struct ProjectTaskOutput
{
    ProjectTaskStatus status = ProjectTaskStatus::Succeeded;

    QVariant value;

    QString error;

    static ProjectTaskOutput success(QVariant value = {})
    {
        ProjectTaskOutput output;

        output.status = ProjectTaskStatus::Succeeded;
        output.value = std::move(value);

        return output;
    }

    static ProjectTaskOutput failure(QString error)
    {
        ProjectTaskOutput output;

        output.status = ProjectTaskStatus::Cancelled;
        output.error = std::move(error);

        return output;
    }
};

struct ProjectTaskResult
{
    ProjectTaskId id;

    QString name;

    ProjectTaskStatus status = ProjectTaskStatus::Failed;

    QVariant value;

    QString error;

    [[nodiscard]]
    bool isSuccessful() const noexcept
    {
        return status == ProjectTaskStatus::Succeeded;
    }

    [[nodiscard]]
    bool isCancelled() const noexcept
    {
        return status == ProjectTaskStatus::Cancelled;
    }
};

}

Q_DECLARE_METATYPE(RogueBuilder::Editor::ProjectTaskStatus)
Q_DECLARE_METATYPE(RogueBuilder::Editor::ProjectTaskResult)

#endif // PROJECTTASKTYPES_H
