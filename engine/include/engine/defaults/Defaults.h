#pragma once

#include <datamodel/Instance.h>

namespace Engine {
	class Defaults : public Instance {
	public:
		Defaults();

		static void properties(ClassDescriptor* desc);
	};
}