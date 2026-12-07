#include "ProjectHeader.h"

#include <QLabel>
#include <QVBoxLayout>

namespace RogueBuilder::Editor
{

ProjectHeader::ProjectHeader(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("ProjectHeader");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0 ,0);
    layout->setSpacing(4);

    auto *title = new QLabel(QStringLiteral("RogueBuilder"));

    title->setObjectName("ProjectHeaderTitle");

    auto *subtitle = new QLabel(QStringLiteral("Game Development Enviroment"));

    subtitle->setObjectName("ProjectHeaderSubtitle");

    layout->addWidget(title);
    layout->addWidget(subtitle);

}

}


