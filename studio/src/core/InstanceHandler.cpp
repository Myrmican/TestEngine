#include <core/InstanceHandler.h>
#include <engine/core/Reflection.h>
#include <ui/docks/Explorer.h>
#include <datamodel/Instance.h>
#include <ui/window/MainWindow.h>
#include <QTreeWidgetItem>
#include <string>
#include <iostream>

namespace Engine {
    InsertInstanceSet insertInstance(std::string className, QTreeWidgetItem* parentItem, MainWindow* mainWindow) {
        if (!mainWindow) return {};

        Explorer* explorer = mainWindow->findChild<Explorer*>();
        if (!explorer) return {};

        InstancePtr newInstance = Engine::CreateInstance(className);
        Instance* parentInstance = Engine::GetEngineInstance(parentItem);

        if (!parentInstance && explorer->m_project->getEngine()->getDataModel().get())
            parentInstance = explorer->m_project->getEngine()->getDataModel().get();

        if (!parentInstance || !newInstance) {
            return {};
        }

        Instance* rawInstance = newInstance.get();
        newInstance->setParent(parentInstance);

        QTreeWidgetItem* treeItem = explorer->AddItem(parentItem, rawInstance);
        return InsertInstanceSet{ treeItem, rawInstance };
    }
}