#include <datamodel/instances/Canvas.h>
#include <core/Reflection.h>

namespace Engine {
	REGISTER_CREATABLE(Canvas, OverlayBase);
	Canvas::Canvas(std::string_view name) : OverlayBase(name.data()) {

	}

	void Canvas::setEnabled(const bool enabled) {
		if (m_enabled != enabled) {
			changing.call("Enabled", enabled);
			m_enabled = enabled;
			changed.call("Enabled");

		}
	}

	void Canvas::properties(ClassDescriptor* desc) {
		
	}

}