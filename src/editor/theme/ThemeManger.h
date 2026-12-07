#ifndef THEMEMANGER_H
#define THEMEMANGER_H

#include <QObject>
#include <QString>

namespace RogueBuilder::Editor
{

class ThemeManger : public QObject
{
    Q_OBJECT

public:
    ThemeManger(QObject *parent = nullptr);

    bool applyTheme(const QString &themeId, QString *error = nullptr);
    QString currentTheme() const;

signals:
    void themeChanged(const QString &themeId);

private:
    bool isValidThemeId(const QString &themeId) const;
    bool isSafeStyleSheetPath(const QString &path) const;

    QString _currentTheme;
};

}
#endif // THEMEMANGER_H
