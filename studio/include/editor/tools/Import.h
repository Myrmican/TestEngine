#pragma once

#include <editor/tools/Tool.h>
#include <project/Project.h>
#include <asset/ImportModel.h>
#include <ui/window/MainWindow.h>
#include <QStandardPaths>
#include <QFileDialog>
#include <QToolBar>

namespace Engine::Tools {
	class Import : public StudioButtonTool {
	public:
		Import(QWidget* parent) : StudioButtonTool(parent, "Import", "Import local content to your game", "Ctrl+M") {
			setCheckable(false);

			Project* project = ProjectManager::getProject(this);
			if (!project) return;

			connect(this, &QToolButton::clicked, this, [this, parent]() {
				QString path = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);

				QString filePath = QFileDialog::getOpenFileName(
					parent,
					"Import asset",
					path,
					"Mesh files (*.fbx, *.obj);;Audio files(*.mp3, *.ogg);;Video files (*.mp4, *.mov)");
				if (filePath.isEmpty()) return;

				QFileInfo fileInfo(filePath);

				if (fileInfo.suffix() == "obj" || fileInfo.suffix() == "fbx") {
					Editor::importModel(parent->window(), fileInfo);
				}
				});
		};
	};

	STUDIO_TOOL(Import);
}