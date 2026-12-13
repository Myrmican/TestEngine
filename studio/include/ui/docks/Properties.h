#pragma once

#include <QObject>
#include <QEvent>
#include <unordered_map>
#include <string>
#include <ui/docks/EditorDock.h>
#include <project/Project.h>

class MainWindow;
class QTreeWidget;
class QTreeWidgetItem;

namespace Engine {
    class Instance;
    class Property;
}

class Properties : public EditorDock {
    Q_OBJECT

public:
    Project* m_project;
    QTreeWidget* treeWidget;

    Properties(MainWindow* window, Project* project);
    ~Properties() override;

    void AddProperty(Engine::Instance* instance, const Engine::Property* property);
    QTreeWidgetItem* GetOrCreateCategory(const std::string& categoryName);
    void InspectInstance(Engine::Instance* selectedInstance);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
	std::unordered_map<std::string, QTreeWidgetItem*> m_propertyItems;
};