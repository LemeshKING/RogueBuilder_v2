#ifndef EDITORMAINWINDOW_H
#define EDITORMAINWINDOW_H

#include <QMainWindow>

namespace RogueBuilder::Editor {

class EditorMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    EditorMainWindow(const QString &projectFilePath, QWidget *parent = nullptr);

signals:
    void requestProjectManager();
};

}
#endif // EDITORMAINWINDOW_H
