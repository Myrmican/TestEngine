#pragma once

#include <editor/tools/Tool.h>
#include <engine/rendering/Renderer.h>
#include <project/Project.h>
#include <editor/EngineViewport.h>
#include <editor/EditorWindow.h>
#include <QToolBar>

namespace Engine::Tools {
	class Wireframe : public StudioButtonTool {
	public:
		Wireframe(QWidget* parent) : StudioButtonTool(parent, "Wireframe", "Toggle wireframe mode") {
			connect(this, &QToolButton::clicked, this, [this, parent]() {
                Project* project = ProjectManager::getProject(this);
                if (!project) {
                    return;
                }

                Engine::EditorWindow* editorWindow = project->getEditorWindow();
                if (!editorWindow) {
                    return;
                }

                if (EngineViewport* viewport = editorWindow->getViewport()) {
					Engine::Renderer* renderer = viewport->getRenderer();

                    renderer->setWireframeMode(this->isChecked());
                }
			});
		};
	};

    STUDIO_TOOL(Wireframe);
}