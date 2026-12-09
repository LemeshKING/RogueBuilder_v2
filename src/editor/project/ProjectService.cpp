#include "ProjectService.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStringList>

namespace RogueBuilder::Editor
{

namespace
{

void setError(QString *error, const QString &message)
{
    if (error)
        *error = message;
}

bool isCancellationRequested(IProjectOperationProgress* progress)
{
    return progress && progress->isCancellationRequested();
}

void removeIncompleteProject(const QString& projectRoot, QString* error)
{
    if (projectRoot.isEmpty())
        return;

    if (!QFileInfo::exists(projectRoot))
        return;

    QDir directory(projectRoot);

    if (!directory.removeRecursively())
    {
        if (error && !error->isEmpty())
            *error += '\n';

        if (error)
            *error += QStringLiteral("Не удалось полностью удалить незавершённый проект: %1").arg(projectRoot);

    }
}

bool cancelProjectCreation(const QString& projectRoot, QString* error)
{
    setError(error, QStringLiteral("Создание проекта отменено."));

    removeIncompleteProject(projectRoot, error);

    return false;
}

}

bool ProjectService::isVaildProjectName(const QString &name, QString *error)
{
    const QString value = name.trimmed();

    if(value.isEmpty())
    {
        if(error)
           *error = QStringLiteral("Введите название проекта");

        return false;
    }

    if(value == "." || value == ".." || value.endsWith('.') || value.endsWith(' '))
    {
        if(error)
            *error = QStringLiteral("Недопустимое название проекта");

        return false;
    }

    const QString forbidden = QStringLiteral("<>:\"/\\|?*");

    for (const QChar ch : value)
    {
        if(ch.isNull() || ch.unicode() < 32 || forbidden.contains(ch))
        {
            if(error)
                *error = QStringLiteral("Название содержит недопустимые символы");

            return false;
        }
    }

    const QString baseName = value.section('.', 0, 0).toUpper();

    const QStringList reservedNames = {
        QStringLiteral("CON"),
        QStringLiteral("PRN"),
        QStringLiteral("AUX"),
        QStringLiteral("NUL"),
        QStringLiteral("COM1"),
        QStringLiteral("COM2"),
        QStringLiteral("COM3"),
        QStringLiteral("COM4"),
        QStringLiteral("COM5"),
        QStringLiteral("COM6"),
        QStringLiteral("COM7"),
        QStringLiteral("COM8"),
        QStringLiteral("COM9"),
        QStringLiteral("LPT1"),
        QStringLiteral("LPT2"),
        QStringLiteral("LPT3"),
        QStringLiteral("LPT4"),
        QStringLiteral("LPT5"),
        QStringLiteral("LPT6"),
        QStringLiteral("LPT7"),
        QStringLiteral("LPT8"),
        QStringLiteral("LPT9")
    };

    if(reservedNames.contains(baseName))
    {
        if(error)
            *error = QStringLiteral("Это имя зарезервированно Windows");

        return false;
    }

    return true;
}

bool ProjectService::isSafeRelativePath(const QString &path)
{
    QString normalized = QDir::fromNativeSeparators(path);

    if(normalized.isEmpty())
        return false;

    if(QDir::isAbsolutePath(normalized))
        return false;

    if(normalized.contains(':'))
        return false;

    const QStringList segmants = normalized.split('/');

    if(segmants.contains("..") || segmants.contains("."))
        return false;

    return true;
}

bool ProjectService::createProject(const QString &location, const QString &name, const QString &dimension, ProjectInfo *result, QString *error, IProjectOperationProgress *progress)
{
    if(progress)
        progress->reportProgress(0, QStringLiteral("Проверка параметров проекта..."));

    if(isCancellationRequested(progress))
        return cancelProjectCreation({}, error);

    const QString projectName = name.trimmed();

    if(!isVaildProjectName(projectName, error))
        return false;

    const QStringList dimensions = {
        QStringLiteral("2D"),
        QStringLiteral("2.5D"),
        QStringLiteral("3D")
    };

    if(!dimensions.contains(dimension))
    {
        if(error)
            *error = QStringLiteral("Неизвестный тип проекта.");

        return false;
    }

    const QFileInfo locationInfo(location);

    if(!locationInfo.exists() || !locationInfo.isDir() || !locationInfo.isWritable())
    {
        if(error)
            *error = QStringLiteral("Папка расположения не существует или недоступна для записи");

        return false;
    }

    QDir parentDirectory(locationInfo.absoluteFilePath());

    if (progress)
        progress->reportProgress(5,QStringLiteral("Проверка расположения проекта..."));

    if (isCancellationRequested(progress))
        return cancelProjectCreation({}, error);

    if(parentDirectory.exists(projectName))
    {
        if(error)
            *error = QStringLiteral("Папка с таким название уже существует");

        return false;
    }

    if(!parentDirectory.mkdir(projectName))
    {
        if(error)
            *error = QStringLiteral("Не удалось создать каталог проекта");

        return false;
    }

    const QString rootPath = parentDirectory.absoluteFilePath(projectName);

    QDir rootDirectory(rootPath);

    const QStringList directories = {
        "Assets/Textures",
        "Assets/Materials",
        "Assets/Audio",
        "Assets/Prefabs",

        "Scenes",

        "Scripts/Cpp",

        "Source",

        "Config",

        ".roguebuilder/Cache",
        ".roguebuilder/ImportedAssets",
        ".roguebuilder/AssetDatabase"
    };

    const int totalDirectories = directories.size();
    int i = 0;

    for(const QString &directory : directories)
    {
        if (isCancellationRequested(progress))
        {
            return cancelProjectCreation(rootPath, error);
        }

        if(!rootDirectory.mkpath(directory))
        {
            if(error)
                *error = QStringLiteral("Не удалось создать каталог: %1").arg(directory);

            removeIncompleteProject(rootPath, error);
            return false;
        }

        const int percentage = 10 + ((i + 1) * 65) / totalDirectories;
        if (progress)
            progress->reportProgress(percentage, QStringLiteral("Создание каталога: %1").arg(directory));

    }

    if (isCancellationRequested(progress))
        return cancelProjectCreation(rootPath, error);

    if (progress)
        progress->reportProgress(80, QStringLiteral("Подготовка настроек проекта..."));


    QJsonObject project;
    project["name"] = projectName;
    project["engineVersion"] = "0.1.0";

    QJsonObject settings;
    settings["dimension"] = dimension;
    settings["startupScene"] = "";

    QJsonObject paths;
    paths["assets"] = "Assets";
    paths["scenes"] = "Scenes";
    paths["scripts"] = "Scripts";
    paths["source"] = "Source";

    QJsonObject document;
    document["formatVersion"] = CurrentFormatVersion;
    document["project"] = project;
    document["settings"] = settings;
    document["paths"] = paths;

    if (isCancellationRequested(progress))
        return cancelProjectCreation(rootPath, error);

    if (progress)
        progress->reportProgress(90, QStringLiteral("Запись project.json..."));


    const QString projectFilePath = rootDirectory.filePath("project.json");

    QSaveFile file(projectFilePath);

    if (!file.open(QIODevice::WriteOnly))
    {
        if (error)
            *error = file.errorString();

        rootDirectory.removeRecursively();
        return false;
    }

    const QByteArray json = QJsonDocument(document).toJson(QJsonDocument::Indented);

    if (file.write(json) != json.size())
    {
        if (error)
            *error = file.errorString();

        rootDirectory.removeRecursively();
        return false;
    }

    if (!file.commit())
    {
        if (error)
            *error = file.errorString();

        rootDirectory.removeRecursively();
        return false;
    }

    if (result)
    {
        result->name = projectName;
        result->projectFilePath =
            QFileInfo(projectFilePath).absoluteFilePath();
        result->rootPath =
            QFileInfo(rootPath).absoluteFilePath();
        result->dimension = dimension;
        result->engineVersion = "0.1.0";
    }
    if (progress)
    {
        progress->reportProgress(100,QStringLiteral("Проект успешно создан."));
    }

    return true;
}

bool ProjectService::loadProject(const QString& projectFilePath, ProjectInfo *result, QString *error)
{
    const QFileInfo projectFileInfo(projectFilePath);

    if (!projectFileInfo.exists() ||
        !projectFileInfo.isFile() ||
        projectFileInfo.fileName() != "project.json")
    {
        if (error)
            *error = QStringLiteral(
                "Выбранный файл не является project.json."
                );

        return false;
    }

    QFile file(projectFileInfo.absoluteFilePath());

    if (!file.open(QIODevice::ReadOnly))
    {
        if (error)
            *error = file.errorString();

        return false;
    }

    QJsonParseError parseError;

    const QJsonDocument document =
        QJsonDocument::fromJson(file.readAll(), &parseError);

    if (parseError.error != QJsonParseError::NoError ||
        !document.isObject())
    {
        if (error)
            *error = QStringLiteral(
                "Файл проекта содержит некорректный JSON."
                );

        return false;
    }

    const QJsonObject root = document.object();

    if (!root.value("formatVersion").isDouble())
    {
        if (error)
            *error = QStringLiteral(
                "В файле отсутствует версия формата проекта."
                );

        return false;
    }

    const int formatVersion =
        root.value("formatVersion").toInt(-1);

    if (formatVersion != CurrentFormatVersion)
    {
        if (error)
            *error = QStringLiteral(
                         "Неподдерживаемая версия формата проекта: %1"
                         ).arg(formatVersion);

        return false;
    }

    if (!root.value("project").isObject() ||
        !root.value("settings").isObject() ||
        !root.value("paths").isObject())
    {
        if (error)
            *error = QStringLiteral(
                "Структура файла проекта повреждена."
                );

        return false;
    }

    const QJsonObject project =
        root.value("project").toObject();

    const QJsonObject settings =
        root.value("settings").toObject();

    const QJsonObject paths =
        root.value("paths").toObject();

    const QString name =
        project.value("name").toString();

    if (!isVaildProjectName(name, error))
        return false;

    const QString dimension =
        settings.value("dimension").toString();

    if (dimension != "2D" &&
        dimension != "2.5D" &&
        dimension != "3D")
    {
        if (error)
            *error = QStringLiteral(
                "В проекте указано неизвестное измерение."
                );

        return false;
    }

    const QStringList requiredPaths = {
        "assets", "scenes", "scripts", "source"
    };

    for (const QString& key : requiredPaths)
    {
        const QString path = paths.value(key).toString();

        if (!isSafeRelativePath(path))
        {
            if (error)
                *error = QStringLiteral(
                             "Некорректный относительный путь: %1"
                             ).arg(key);

            return false;
        }
    }

    if (result)
    {
        result->name = name;
        result->projectFilePath =
            projectFileInfo.absoluteFilePath();
        result->rootPath =
            projectFileInfo.absolutePath();
        result->dimension = dimension;
        result->engineVersion =
            project.value("engineVersion").toString();
    }

    return true;
}

}