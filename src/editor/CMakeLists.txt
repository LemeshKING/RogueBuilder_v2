set(RB_DARK_THEME_DIR "${PROJECT_SOURCE_DIR}/resources/themes/Dark")

qt_add_executable(RogueBuilderEditor
    main.cpp
    project/ProjectService.h project/ProjectService.cpp


    main_window/EditorMainWindow.h main_window/EditorMainWindow.cpp
    theme/ThemeManger.h theme/ThemeManger.cpp
    project/ProjectInfo.h
    project/RecentProjectsStore.h project/RecentProjectsStore.cpp
    project/windows/ProjectManagerWindow.h project/windows/ProjectManagerWindow.cpp
    project/dialogs/NewProjectDialog.h project/dialogs/NewProjectDialog.cpp
    project/widgets/ProjectHeader.h project/widgets/ProjectHeader.cpp
    project/widgets/ProjectActionsPanel.h project/widgets/ProjectActionsPanel.cpp
    project/widgets/RecentProjectsPanel.h project/widgets/RecentProjectsPanel.cpp
    project/widgets/RecentProjectsList.h project/widgets/RecentProjectsList.cpp
    project/widgets/NewProjectForm.h project/widgets/NewProjectForm.cpp
    project/widgets/ProjectLocationField.h project/widgets/ProjectLocationField.cpp
    application/EditorApplicationController.h application/EditorApplicationController.cpp
    project/widgets/RecentProjectItemWidget.h project/widgets/RecentProjectItemWidget.cpp
    project/async/ProjectTaskManager.h project/async/ProjectTaskManager.cpp
    project/async/ProjectTaskTypes.h
    project/async/ProjectTaskContext.h
    project/async/ProjectTaskContext.cpp
    project/async/IProjectTask.h
    project/async/tasks/CreateProjectTask.h project/async/tasks/CreateProjectTask.cpp
    project/async/ProjectTaskEvent.h
    project/async/ProjectTaskRunnable.h project/async/ProjectTaskRunnable.cpp
    project/async/TaskException.h
    project/widgets/ProjectTaskProgressDialog.h project/widgets/ProjectTaskProgressDialog.cpp
    project/async/IProjectOperationProgress.h

)

qt_add_resources(RogueBuilderEditor RogueBuilderDarkTheme
    PREFIX "/themes/dark"
    
	BASE "${RB_DARK_THEME_DIR}"
	
	FILES
		"${RB_DARK_THEME_DIR}/theme.json"
		"${RB_DARK_THEME_DIR}/base.qss"
		
		"${RB_DARK_THEME_DIR}/controls/buttons.qss"
		"${RB_DARK_THEME_DIR}/controls/inputs.qss"
		"${RB_DARK_THEME_DIR}/controls/lists.qss"
		
		"${RB_DARK_THEME_DIR}/windows/project_manager.qss"
		"${RB_DARK_THEME_DIR}/windows/new_project.qss"
		"${RB_DARK_THEME_DIR}/windows/editor.qss"
		
		"${RB_DARK_THEME_DIR}/panels/dock_widgets.qss"
                "${RB_DARK_THEME_DIR}/windows/project_task_progress.qss"
)

target_link_libraries(
    RogueBuilderEditor
    PRIVATE
    RogueBuilder::Engine
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    Qt6::Concurrent
)

set_target_properties(
    RogueBuilderEditor
    PROPERTIES
    OUTPUT_NAME "RogueBuilderEditor"
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)