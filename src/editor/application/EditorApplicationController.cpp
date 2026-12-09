#include "EditorApplicationController.h"

#include "../project/windows/ProjectManagerWindow.h"
#include "../main_window/EditorMainWindow.h"


#include <QApplication>
#include <QCoreApplication>
#include <QSettings>
#include <QDebug>

namespace RogueBuilder::Editor {

EditorApplicationController::EditorApplicationController(QApplication &application)
    : QObject(&application),
    _application(application)
{
    QCoreApplication::setOrganizationName(QStringLiteral("RogueBuilder"));
    QCoreApplication::setApplicationName(QStringLiteral("RogueBuilderEditor"));
    QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0"));
}

void EditorApplicationController::start()
{
    QSettings settings;

    const QString themeId = settings.value("apperance/theme", "dark").toString();

    QString themeError;

    if(!_themeManager.applyTheme(themeId, &themeError))
    {
        qWarning() << "Theme loading failed: " << themeError;
        _themeManager.applyTheme("dark");
    }

    _projectManager = new ProjectManagerWindow(_projectTaskManager);
    connect(_projectManager, &ProjectManagerWindow::projectOpened, this, &EditorApplicationController::openProject);
    _projectManager->show();
}

void EditorApplicationController::openProject(const QString &projectFilePath)
{
    if(_editorWindow)
    {
        _editorWindow->close();
        _editorWindow->deleteLater();
        _editorWindow = nullptr;
    }

    _projectManager->hide();

    _editorWindow = new EditorMainWindow(projectFilePath);

    connect(_editorWindow, &EditorMainWindow::requestProjectManager, this, &EditorApplicationController::returnToProjectManager);
    connect(_editorWindow, &QObject::destroyed, this, [this]()
    {
        _editorWindow = nullptr;
    });

    _editorWindow->show();

}

void EditorApplicationController::returnToProjectManager()
{
    if(_editorWindow)
    {
        EditorMainWindow *oldEditor = _editorWindow;

        _editorWindow = nullptr;

        oldEditor->close();
        oldEditor->deleteLater();
    }

    if(_projectManager)
    {
        _projectManager->show();
        _projectManager->raise();
        _projectManager->activateWindow();
    }
}

}