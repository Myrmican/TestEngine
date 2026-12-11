#pragma once

#include <editor/tools/Tool.h>
#include <project/Project.h>
#include <ui/window/MainWindow.h>
#include <engine/datamodel/instances/BasePart.h>
#include <engine/services/selection/Selection.h>
#include <QToolBar>

namespace Engine::Tools {
	class Static : public StudioButtonTool {
	public:
		Static(QWidget* parent) : StudioButtonTool(parent, "Static", "Toggle if the selected instances are static") {
			setEnabled(false);

			Project* project = ProjectManager::getProject(parent);

			Engine::Selection* selectionService = project->getEngine()->getProvider()->getService<Engine::Selection>();

			connect(this, &QToolButton::clicked, this, [this, parent, selectionService]() {
				if (selectionService) {
					std::vector<Engine::Instance*> selectedInstances = selectionService->get();
					if (selectedInstances.empty() || selectedInstances.front() == nullptr) return;

					for (Engine::Instance* instance : selectedInstances) {
						if (instance) {
							BasePart* basePart = dynamic_cast<BasePart*>(instance);
							if (basePart == nullptr) continue;

							basePart->setStatic(isChecked());
						}
					}
				}
				});

			selectionService->selectionChanged.connect([this, selectionService]() {
				std::vector<Engine::Instance*> selectedInstances = selectionService->get();
				if (selectedInstances.empty() || selectedInstances.front() == nullptr) {
					setChecked(false);
					setEnabled(false);
					return;
				}

				bool allStatic = true;
				for (Engine::Instance* instance : selectedInstances) {
					if (instance) {
						BasePart* basePart = dynamic_cast<BasePart*>(instance);
						if (basePart == nullptr) {
							setEnabled(false);
							allStatic = false;
							continue;
						} 

						setEnabled(true);

						if (!basePart->isStatic()) {
							allStatic = false;
							break;
						}
					}
				}

				setChecked(allStatic);
				});
		};
	}; 
}