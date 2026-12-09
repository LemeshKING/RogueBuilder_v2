#ifndef IPROJECTOPERATIONPROGRESS_H
#define IPROJECTOPERATIONPROGRESS_H

#include <QString>

namespace RogueBuilder::Editor
{
class IProjectOperationProgress
{
public:

    virtual ~IProjectOperationProgress() = default;

    virtual bool isCancellationRequested() const noexcept = 0;

    virtual void reportProgress(int percentage, const QString& message = {}) = 0;
};

}

#endif // IPROJECTOPERATIONPROGRESS_H
