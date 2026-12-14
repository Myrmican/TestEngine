#include <editor/tools/Tool.h>

namespace Engine::Tools {
	class Scale : public StudioButtonTool {
	public:
		Scale(QWidget* parent) : StudioButtonTool(parent, "Scale", "Rescale objects in the world.", "3") {

			connect(this, &QToolButton::toggled, this, [this]() {
				
				});
		};
	};

	STUDIO_TOOL(Scale);
}