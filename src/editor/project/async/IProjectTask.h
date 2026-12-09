#ifndef IPROJECTTASK_H
#define IPROJECTTASK_H

#include "ProjectTaskTypes.h"

#include <QString>

namespace RogueBuilder::Editor {

class ProjectTaskContext;

class IProjectTask
{
public:

    virtual ~IProjectTask() = default;

    virtual QString name() const = 0;

    virtual ProjectTaskOutput execute(ProjectTaskContext &context) = 0;
};

}

#endif // IPROJECTTASK_H
