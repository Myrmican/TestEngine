#pragma once

#include <datamodel/instances/CanvasBase.h>

namespace Engine {
	class Canvas : public CanvasBase {
	public:
		Canvas(std::string_view name = "Canvas");

		static void properties(ClassDescriptor* desc);

	private:
		bool m_enabled = true;
	};
}