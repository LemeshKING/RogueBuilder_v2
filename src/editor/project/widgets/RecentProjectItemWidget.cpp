#include "RecentProjectItemWidget.h"

#include <QLabel>
#include <QDir>
#include <QVBoxLayout>
#include <QStyle>

namespace RogueBuilder::Editor {

RecentProjectItemWidget::RecentProjectItemWidget(const ProjectInfo &project, QWidget *parent)
    : QWidget(parent)
{
    setObjectName("RecentProjectItem");

    setAttribute(Qt::WA_StyledBackground, true);
    setAttribute(Qt::WA_TransparentForMouseEvents, true);

    auto *layout = new QVBoxLayout(this);

    layout->setContentsMargins(12, 9, 12, 9);
    layout->setSpacing(4);

    _nameLabel = new QLabel(project.name, this);
    _nameLabel->setObjectName("RecentProjectName");

    _pathLabel = new QLabel(QDir::toNativeSeparators(project.rootPath), this);

    _pathLabel->setObjectName("RecentProjectPath");
    _pathLabel->setToolTip(project.projectFilePath);

    layout->addWidget(_nameLabel);
    layout->addWidget(_pathLabel);


}

void RecentProjectItemWidget::setSelected(bool selected)
{
    if(property("selected").toBool() == selected)
        return;

    setProperty("selected", selected);

    style()->unpolish(this);
    style()->polish(this);

    update();
}

QSize RecentProjectItemWidget::sizeHint() const
{
    return QSize(200, 66);
}

}