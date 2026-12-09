#ifndef RECENTPROJECTITEMWIDGET_H
#define RECENTPROJECTITEMWIDGET_H

#include <QWidget>

#include "../ProjectInfo.h"

class QLabel;

namespace RogueBuilder::Editor {

class RecentProjectItemWidget : public QWidget
{
public:
    RecentProjectItemWidget(const ProjectInfo &project, QWidget *parent = nullptr);

    void setSelected(bool selected);

    QSize sizeHint() const override;

private:

    QLabel *_nameLabel = nullptr;
    QLabel *_pathLabel = nullptr;
};

}
#endif // RECENTPROJECTITEMWIDGET_H
