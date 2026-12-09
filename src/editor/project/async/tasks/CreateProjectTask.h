#ifndef CREATEPROJECTTASK_H
#define CREATEPROJECTTASK_H

#include "../IProjectTask.h"

namespace RogueBuilder::Editor {

class CreateProjectTask : public IProjectTask
{
public:

    CreateProjectTask(QString location, QString name, QString dimension);

    QString name() const override;

    ProjectTaskOutput execute(ProjectTaskContext &context) override;

private:

    QString _location;
    QString _projectName;
    QString _dimension;
};

}
#endif // CREATEPROJECTTASK_H
