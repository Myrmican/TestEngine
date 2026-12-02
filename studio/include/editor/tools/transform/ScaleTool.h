#include <editor/tools/Tool.h>

namespace Engine::Tools {
	class Scale : public StudioButtonTool {
	public:
		Scale(QWidget* parent) : StudioButtonTool(parent, "Scale", "Rescale objects in the world.") {

			connect(this, &QToolButton::toggled, this, [this]() {
				
				});
		};
	};
}