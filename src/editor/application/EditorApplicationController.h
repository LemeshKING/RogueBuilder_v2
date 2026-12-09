#ifndef EDITORAPPLICATIONCONTROLLER_H
#define EDITORAPPLICATIONCONTROLLER_H

#include <QObject>

#include "../theme/ThemeManger.h"
#include "../project/async/ProjectTaskManager.h"

class QApplication;

namespace RogueBuilder::Editor
{

class ProjectManagerWindow;
class EditorMainWindow;

class EditorApplicationController : public QObject
{
public:
    EditorApplicationController(QApplication &application);

    void start();

private:

    void openProject(const QString &projectFilePath);
    void returnToProjectManager();

    QApplication &_application;

    ThemeManger _themeManager;

    ProjectManagerWindow *_projectManager = nullptr;
    EditorMainWindow *_editorWindow = nullptr;

    ProjectTaskManager _projectTaskManager;
};

}
#endif // EDITORAPPLICATIONCONTROLLER_H
