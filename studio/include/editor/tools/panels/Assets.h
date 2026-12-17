#pragma once

#include <editor/tools/Tool.h>
#include <project/Project.h>
#include <ui/window/MainWindow.h>
#include <ui/docks/EditorDock.h>
#include <core/Event.h>
#include <QToolBar>

static EditorDock* connectToggle(QWidget* parent, bool& isConnected, auto* tool) {
	QWidget* window = parent->window();
	EditorDock* assetsDock = window->findChild<EditorDock*>("AssetsDock");
	if (!assetsDock) return nullptr;

	if (!isConnected) {
		QObject::connect(assetsDock, &EditorDock::visibilityChanged, tool, &QToolButton::setChecked);
		isConnected = true;
	}
	
	return assetsDock;
}

namespace Engine::Tools {
	class Assets : public StudioButtonTool {
	public:
		Assets(QWidget* parent) : StudioButtonTool(parent, "Assets", "Toggle visibility of the Assets panel") {
			Project* project = ProjectManager::getProject(this);
			if (!project) return;

			bool isConnected = false;

			connectToggle(parent, isConnected, this);

			connect(this, &QToolButton::clicked, this, [this, parent, &isConnected]() mutable {
				EditorDock* assetsDock = connectToggle(parent, isConnected, this);

				assetsDock->setVisible(isChecked());
				});
		};
	};

	STUDIO_TOOL(Assets);
}