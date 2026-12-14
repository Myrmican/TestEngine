#include <editor/tools/Tool.h>

namespace Engine::Tools {
	class Rotate : public StudioButtonTool {
	public:
		Rotate(QWidget* parent) : StudioButtonTool(parent, "Rotate", "Rotate objects in the world.", "4") {

			connect(this, &QToolButton::toggled, this, [this]() {
				
				});
		};
	};

	STUDIO_TOOL(Rotate);
}