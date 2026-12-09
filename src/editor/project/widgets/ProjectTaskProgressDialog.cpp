#include "ProjectTaskProgressDialog.h"

#include <QCloseEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QVBoxLayout>

namespace RogueBuilder::Editor {

ProjectTaskProgressDialog::ProjectTaskProgressDialog(const QString &title, QWidget *parent)
    : QDialog(parent)
{
    setObjectName("ProjectTaskProgressDialog");

    setWindowTitle(title);

    setWindowModality(Qt::WindowModal);
    setModal(true);

    setFixedWidth(420);

    setWindowFlag(Qt::WindowCloseButtonHint, false);

    auto *layout = new QVBoxLayout(this);

    layout->setContentsMargins(24, 22, 24, 22);
    layout->setSpacing(16);

    auto* titleLabel = new QLabel(title, this);

    titleLabel->setObjectName("TaskProgressTitle");

    _messageLabel = new QLabel( QStringLiteral("Подготовка..."),this);

    _messageLabel->setObjectName("TaskProgressMessage");

    _messageLabel->setWordWrap(true);

    _progressBar = new QProgressBar(this);

    _progressBar->setObjectName("TaskProgressBar");

    _progressBar->setRange(0, 100);
    _progressBar->setValue(0);
    _progressBar->setTextVisible(true);

    _cancelButton = new QPushButton(QStringLiteral("Отмена"), this);

    _cancelButton->setObjectName("TaskProgressCancelButton");

    auto* buttonLayout = new QHBoxLayout();

    buttonLayout->addStretch();
    buttonLayout->addWidget(_cancelButton);

    layout->addWidget(titleLabel);
    layout->addWidget(_messageLabel);
    layout->addWidget(_progressBar);
    layout->addLayout(buttonLayout);

    connect(_cancelButton,&QPushButton::clicked,this,&ProjectTaskProgressDialog::requestCancelling);
}

void ProjectTaskProgressDialog::setProgress(
    int percentage,
    const QString& message)
{
    if (_cancellationRequested || _finished)
        return;

    _progressBar->setValue(percentage);

    if (!message.isEmpty())
        _messageLabel->setText(message);
}


void ProjectTaskProgressDialog::setCancelling()
{
    if (_cancellationRequested || _finished)
        return;

    _cancellationRequested = true;

    _cancelButton->setEnabled(false);

    _messageLabel->setText(QStringLiteral("Отмена операции..."));
}


bool ProjectTaskProgressDialog::isCancelling() const noexcept
{
    return _cancellationRequested;
}


void ProjectTaskProgressDialog::requestCancelling()
{
    if (_cancellationRequested || _finished)
        return;

    setCancelling();

    emit cancelRequested();
}


void ProjectTaskProgressDialog::reject()
{
    // Escape также запрашивает отмену,
    // но не закрывает окно немедленно.
    requestCancelling();
}


void ProjectTaskProgressDialog::closeEvent(QCloseEvent* event)
{
    if (!_finished)
    {
        event->ignore();

        requestCancelling();

        return;
    }

    QDialog::closeEvent(event);
}


void ProjectTaskProgressDialog::finishAndClose()
{
    if (_finished)
        return;

    _finished = true;

    QDialog::accept();
}

}
