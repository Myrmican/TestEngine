#include <datamodel/instances/CanvasBase.h>
#include <core/Reflection.h>

namespace Engine {
	REGISTER_INSTANCE(CanvasBase, Instance);
	CanvasBase::CanvasBase(std::string_view name) : Creatable(name.data()) {

	}

	void CanvasBase::setEnabled(const bool enabled) {
		trySetProperty("Enabled", enabled, m_enabled);
	}

	void CanvasBase::properties(ClassDescriptor* desc) {
		desc->addProperty(new TypedProperty<CanvasBase, bool>(
			"Enabled",
			"Data",
			&CanvasBase::isEnabled,
			&CanvasBase::setEnabled
		));
	}

}