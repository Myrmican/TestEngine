#pragma once

#include <memory>
#include <datamodel/DataModel.h>
#include <datamodel/Service.h>
#include <diagnostics/FrameStats.h>

namespace Engine {
	class ServiceProvider;
	
	class EngineInstance {

	public:
		EngineInstance();
		~EngineInstance();

		void init();
		void update(float dt);
		void shutdown();

		std::shared_ptr<DataModel> getDataModel() const { return m_dataModel; }
		Engine::ServiceProvider* getProvider() { return m_sProvider; }

		const FrameStats& getFrameStats() const { return m_frameStats; }
	private:
		std::shared_ptr<DataModel> m_dataModel;
		ServiceProvider* m_sProvider;

		FrameStats m_frameStats;

		bool m_isInitialized = false;
	};
}