#include <QApplication>
#include <QMainWindow>
#include "application/EditorApplicationController.h"


int main(int argc, char* argv[])
{
    QApplication application(argc, argv);

    RogueBuilder::Editor::EditorApplicationController controller(application);

    controller.start();

    return application.exec();
}