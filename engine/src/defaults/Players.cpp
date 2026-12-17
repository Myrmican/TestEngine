#include <defaults/Players.h>
#include <core/Reflection.h>

namespace Engine {
	REGISTER_INSTANCE(PlayerDefaults, Instance);
	PlayerDefaults::PlayerDefaults() : Instance("PlayerDefaults") {
		internalLocked = true;
	}

	void PlayerDefaults::properties(ClassDescriptor* desc) {

	}
}