#include <datamodel/instances/Canvas.h>
#include <core/Reflection.h>

namespace Engine {
	REGISTER_CREATABLE(Canvas, CanvasBase);
	Canvas::Canvas(std::string_view name) : CanvasBase(name.data()) {

	}

	void Canvas::properties(ClassDescriptor* desc) {
		
	}

}