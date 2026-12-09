#ifndef PROJECTTASKPROGRESSDIALOG_H
#define PROJECTTASKPROGRESSDIALOG_H

#include <QDialog>

class QLabel;
class QPushButton;
class QProgressBar;
class QCloseEvent;

namespace RogueBuilder::Editor
{

class ProjectTaskProgressDialog : public QDialog
{
    Q_OBJECT

public:
    ProjectTaskProgressDialog(const QString &title, QWidget *parent = nullptr);

    void setProgress(int percentage, const QString &message);

    void setCancelling();

    void finishAndClose();

    [[nodiscard]]
    bool isCancelling() const noexcept;

signals:

    void cancelRequested();

public slots:

    void reject() override;

protected:

    void closeEvent(QCloseEvent* event) override;


private:

    void requestCancelling();

    QLabel *_messageLabel = nullptr;
    QProgressBar *_progressBar = nullptr;
    QPushButton *_cancelButton = nullptr;
    bool _cancellationRequested = false;
    bool _finished = false;
};

}
#endif // PROJECTTASKPROGRESSDIALOG_H
