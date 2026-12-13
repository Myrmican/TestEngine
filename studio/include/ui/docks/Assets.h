#pragma once

#include <QObject>
#include <ui/docks/EditorDock.h>
#include <project/Project.h>

class MainWindow;

class Assets : public EditorDock {
    Q_OBJECT

public:
    Project* m_project;

    Assets(MainWindow* window, Project* project);
};