#pragma once

#include <editor/tools/Tool.h>

namespace Engine::Tools {
	class Select : public StudioButtonTool {
	public:
		Select(QWidget* parent) : StudioButtonTool(parent, "Select", "Select objects in the world.", "1") {

			connect(this, &QToolButton::toggled, this, [this]() {
				
				});
		};
	};

	STUDIO_TOOL(Select);
}