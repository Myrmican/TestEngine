#pragma once

#include <string>
#include <memory>
#include <QString>
#include <QObject>
#include <QFile>
#include <QFileInfo>
#include <core/Logger.h>
#include <engine/Engine.h>
#include <engine/scripting/ScriptEngine.h>

class MainWindow;
class Explorer;
class QStackedWidget;

namespace Engine {
    class EditorWindow;
}

class Project : public QObject {
    Q_OBJECT
public:
    QString name;
    std::string projectPath = "";
    QFileInfo fileInfo;
    bool is2D = false;

    bool savingInCloud = false;
	std::string primaryLanguage = "Kotlin"; //Remove

    Logger* logger = nullptr;

    bool isSaved = false;
    bool hasPendingChanges = false;

    explicit Project(const QFileInfo fileInfo, const QString projectName = "");
    ~Project();

    Engine::EngineInstance* getEngine() const { return engine.get(); }
    Engine::ScriptEngine* getScriptEngine() const { return scriptEngine.get(); }

    void setEditorWindow(std::unique_ptr<Engine::EditorWindow> window);
    Engine::EditorWindow* getEditorWindow() const { return editorWindow.get(); }

private:
    std::unique_ptr<Engine::EngineInstance> engine;
    std::unique_ptr<Engine::ScriptEngine> scriptEngine;
    std::unique_ptr<Engine::EditorWindow> editorWindow;
};

namespace ProjectManager {
    Project* createNew(MainWindow* parent);
    Project* openFile(MainWindow* parent);
    Project* openProject(QString filePath, QStackedWidget* workspaceStack);
	Project* getProject(QWidget* contextWidget);
}