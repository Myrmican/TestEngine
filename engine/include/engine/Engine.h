#pragma once

#include <memory>
#include <datamodel/DataModel.h>
#include <datamodel/Service.h>
#include <rendering/Renderer.h>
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
		Renderer* getRenderer() const { return m_renderer.get(); }
	private:
		std::shared_ptr<DataModel> m_dataModel;
		ServiceProvider* m_sProvider = nullptr;

		FrameStats m_frameStats;
		std::unique_ptr<Renderer> m_renderer;

		bool m_isInitialized = false;
	};
}