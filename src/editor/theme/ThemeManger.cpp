#include "ThemeManger.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QStandardPaths>

namespace RogueBuilder::Editor
{

ThemeManger::ThemeManger(QObject* parent)
    : QObject(parent)
{
}


QString ThemeManger::currentTheme() const
{
    return _currentTheme;
}


bool ThemeManger::isValidThemeId(
    const QString& themeId) const
{
    static const QRegularExpression expression(
        QStringLiteral("^[a-z0-9_-]+$")
    );

    return expression.match(themeId).hasMatch();
}


bool ThemeManger::isSafeStyleSheetPath(const QString& path) const
{
    if (path.trimmed().isEmpty())
        return false;

    QString normalized = QDir::fromNativeSeparators(path);

    if (QDir::isAbsolutePath(normalized))
        return false;

    if (normalized.contains(':'))
        return false;

    const QStringList segments = normalized.split('/');

    return !segments.contains("..") &&
           !segments.contains(".");
}


bool ThemeManger::applyTheme(const QString& themeId, QString* error)
{
    if (!isValidThemeId(themeId))
    {
        if (error)
            *error = QStringLiteral("Некорректный идентификатор темы.");

        return false;
    }

    // Пользовательская тема имеет приоритет над встроенной.
    const QString customThemeRoot =
        QDir(
            QStandardPaths::writableLocation(
                QStandardPaths::AppDataLocation
            )
        ).filePath("themes/" + themeId);

    const bool hasCustomTheme =
        QFileInfo::exists(
            QDir(customThemeRoot).filePath("theme.json")
        );

    const QString themeRoot = hasCustomTheme
        ? customThemeRoot
        : QStringLiteral(":/themes/") + themeId;

    const QString manifestPath =
        QDir(themeRoot).filePath("theme.json");

    QFile manifestFile(manifestPath);

    if (!manifestFile.open(QIODevice::ReadOnly))
    {
        if (error)
            *error = QStringLiteral(
                "Не удалось открыть описание темы: %1"
            ).arg(themeId);

        return false;
    }

    QJsonParseError parseError;

    const QJsonDocument document =
        QJsonDocument::fromJson(
            manifestFile.readAll(),
            &parseError
        );

    if (parseError.error != QJsonParseError::NoError ||
        !document.isObject())
    {
        if (error)
            *error = QStringLiteral(
                "Файл theme.json содержит некорректный JSON."
            );

        return false;
    }

    const QJsonObject manifest = document.object();

    if (manifest.value("id").toString() != themeId)
    {
        if (error)
            *error = QStringLiteral(
                "Идентификатор темы не совпадает с её каталогом."
            );

        return false;
    }

    const QJsonValue stylesheetsValue =
        manifest.value("stylesheets");

    if (!stylesheetsValue.isArray())
    {
        if (error)
            *error = QStringLiteral(
                "В theme.json отсутствует список stylesheets."
            );

        return false;
    }

    const QJsonArray stylesheets =
        stylesheetsValue.toArray();

    if (stylesheets.isEmpty())
    {
        if (error)
            *error = QStringLiteral(
                "Список таблиц стилей пуст."
            );

        return false;
    }

    QString combinedStylesheet;

    for (const QJsonValue& value : stylesheets)
    {
        if (!value.isString())
        {
            if (error)
                *error = QStringLiteral(
                    "Некорректная запись в списке stylesheets."
                );

            return false;
        }

        const QString relativePath = value.toString();

        if (!isSafeStyleSheetPath(relativePath))
        {
            if (error)
                *error = QStringLiteral(
                    "Недопустимый путь к QSS: %1"
                ).arg(relativePath);

            return false;
        }

        const QString stylesheetPath =
            QDir(themeRoot).filePath(relativePath);

        QFile stylesheetFile(stylesheetPath);

        if (!stylesheetFile.open(QIODevice::ReadOnly))
        {
            if (error)
                *error = QStringLiteral(
                    "Не удалось загрузить таблицу стилей: %1"
                ).arg(relativePath);

            return false;
        }

        combinedStylesheet +=
            QStringLiteral("\n/* %1 */\n").arg(relativePath);

        combinedStylesheet +=
            QString::fromUtf8(stylesheetFile.readAll());

        combinedStylesheet += '\n';
    }

    auto* application =
        qobject_cast<QApplication*>(QCoreApplication::instance());

    if (!application)
    {
        if (error)
            *error = QStringLiteral(
                "QApplication ещё не создан."
            );

        return false;
    }

    // Применяем только после успешной загрузки всех QSS.
    application->setStyleSheet(combinedStylesheet);

    _currentTheme = themeId;

    emit themeChanged(_currentTheme);

    return true;
}

}
