#pragma once

#include <datamodel/Instance.h>

#include <map>
#include <string>
#include <memory>

namespace Engine {
	class EngineInstance;

	class DataModel : public Instance {
	public:
		DataModel(EngineInstance* engine);
		~DataModel() override = default;

		Engine::EngineInstance* getEngine() { return m_engine; };

	private:
		Engine::EngineInstance* m_engine;
	};
}