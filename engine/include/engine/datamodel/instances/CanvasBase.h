#pragma once

#include <datamodel/Instance.h>

namespace Engine {
	class CanvasBase : public Creatable {
	public:
		CanvasBase(std::string_view name);

		bool isEnabled() const { return m_enabled; }

		void setEnabled(const bool enabled);

		static void properties(ClassDescriptor* desc);

	private:
		bool m_enabled = true;
	};
}