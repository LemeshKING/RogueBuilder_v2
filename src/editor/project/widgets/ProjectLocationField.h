#ifndef PROJECTLOCATIONFIELD_H
#define PROJECTLOCATIONFIELD_H

#include <QWidget>

class QLineEdit;

namespace RogueBuilder::Editor
{

class ProjectLocationField : public QWidget
{

    Q_OBJECT

public:
    ProjectLocationField(QWidget *parent = nullptr);

    QString path() const;

    void setPath(const QString &path);

signals:
    void pathChanged(const QString &path);

private:
    void browse();

    QLineEdit *_pathInput = nullptr;
};

}
#endif // PROJECTLOCATIONFIELD_H
