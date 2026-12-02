#include <editor/tools/Tool.h>

namespace Engine::Tools {
	class Move : public StudioButtonTool {
	public:
		Move(QWidget* parent) : StudioButtonTool(parent, "Move", "Move objects in the world.") {

			connect(this, &QToolButton::toggled, this, [this]() {
				
				});
		};
	};
}