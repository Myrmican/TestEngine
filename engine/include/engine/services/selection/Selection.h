#pragma once

#include <datamodel/Instance.h>
#include <core/Event.h>
#include <vector>
#include <span>

namespace Engine {
	class Selection : public Instance {
	public:
		Event<> selectionChanged;

		Selection();

		void set(std::vector<Instance*> instances);
		void add(std::span<Instance* const> instances);
		void remove(std::span<Instance* const> instances);

		const std::vector<Instance*>& get() const { return m_selectedInstances; }

	private:
		std::vector<Instance*> m_selectedInstances;
	};
}