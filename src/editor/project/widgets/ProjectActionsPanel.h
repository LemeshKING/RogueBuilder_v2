#ifndef PROJECTACTIONSPANEL_H
#define PROJECTACTIONSPANEL_H

#include <QWidget>

namespace RogueBuilder::Editor {

class ProjectActionsPanel : public QWidget
{

    Q_OBJECT

public:
    ProjectActionsPanel(QWidget *parent = nullptr);

signals:
    void newProjectRequested();
    void openProjectRequested();
};

}
#endif // PROJECTACTIONSPANEL_H
