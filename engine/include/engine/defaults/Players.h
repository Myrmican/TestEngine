#pragma once

#include <datamodel/Instance.h>

namespace Engine {
	class PlayerDefaults : public Instance {
	public:
		PlayerDefaults();

		static void properties(ClassDescriptor* desc);
	};
}