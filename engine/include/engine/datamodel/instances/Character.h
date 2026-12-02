#pragma once

#include <datamodel/instances/Tool.h>
#include <datamodel/Instance.h>
#include <core/Event.h>
#include <datamodel/instances/Backpack.h>

namespace Engine {
	class Character : public Creatable {
	public:
		Event<> died;

		Character();

		double getHealth() const { return m_health; }

		void setHealth(double health);

		void equipTool(Tool* tool, bool leftHand = false);
		void unequipTools();

		static void properties(ClassDescriptor* desc);

	private:
		double m_health = 100;
		Backpack* m_backpack = nullptr;
	};
}