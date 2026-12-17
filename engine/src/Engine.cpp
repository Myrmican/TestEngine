#include <Engine.h>
#include <datamodel/Service.h>
#include <services/logging/Logging.h>
#include <format>
#include <memory>

namespace Engine {
	EngineInstance::EngineInstance() {
		m_sProvider = new ServiceProvider(this);
        m_dataModel = std::make_shared<DataModel>(this);
	}

    EngineInstance::~EngineInstance() {
        shutdown();
    }

    void EngineInstance::init() {
        if (m_isInitialized) return;

        m_renderer = std::make_unique<Renderer>();

        m_isInitialized = true;

    }

    void EngineInstance::update(float dt) {
        if (!m_isInitialized) return;


    }

    void EngineInstance::shutdown() {
        if (!m_isInitialized) return;

        m_isInitialized = false;
    }
}