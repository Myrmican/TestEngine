#pragma once

#include <QTreeWidgetItem>
#include <QObject>
#include <QEvent>
#include <project/Project.h>
#include <ui/docks/EditorDock.h>
#include <datamodel/DataModel.h>

class MainWindow;

namespace Engine {
    QTreeWidgetItem* GetEngineInstance(QTreeWidget* treeWidget, Instance* instance);
	Instance* GetEngineInstance(QTreeWidgetItem* item);
}

class Explorer : public EditorDock {
    Q_OBJECT

public:
    Project* m_project;
	QTreeWidget* treeWidget;

    Explorer(MainWindow* window, Project* project);

    QTreeWidgetItem* AddItem(QTreeWidgetItem* parentItem, Engine::Instance* instance);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void InstanceAdded();
};