#include <services/selection/Selection.h>
#include <core/Reflection.h>
#include <algorithm>

namespace Engine {
	REGISTER_INTERNAL(Selection);

	Selection::Selection() : Instance("Selection") {
		internalLocked = true;
	}

	void Selection::set(std::vector<Instance*> instances) {
		std::vector<Instance*> cleaned;
		cleaned.reserve(instances.size());

		for (Instance* inst : instances) {
			if (inst && !std::ranges::contains(cleaned, inst)) {
				cleaned.push_back(inst);
			}
		}

		if (cleaned == m_selectedInstances) {
			return;
		}

		m_selectedInstances = std::move(cleaned);
		selectionChanged.call();
	}

	void Selection::add(std::span<Instance* const> instances) {
		bool changed = false;

		for (Instance* inst : instances) {
			if (inst && !std::ranges::contains(m_selectedInstances, inst)) {
				m_selectedInstances.push_back(inst);
				changed = true;
			}
		}

		if (changed) {
			selectionChanged.call();
		}
	}

	void Selection::remove(std::span<Instance* const> instances) {
		const size_t oldSize = m_selectedInstances.size();

		std::erase_if(m_selectedInstances, [&](Instance* selected) {
			return std::ranges::contains(instances, selected);
			});

		if (m_selectedInstances.size() != oldSize) {
			selectionChanged.call();
		}
	}
}