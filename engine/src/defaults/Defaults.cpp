#include <defaults/Defaults.h>
#include <core/Reflection.h>

namespace Engine {
	REGISTER_INSTANCE(Defaults, Instance);
	Defaults::Defaults() : Instance("Defaults") {
		internalLocked = true;
	}

	void Defaults::properties(ClassDescriptor* desc) {

	}
}