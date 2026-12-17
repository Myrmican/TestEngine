#include <client/ClientRunner.h>
#include <datamodel/instances/Camera.h>
#include <iostream>

namespace Client {
	ClientRunner::ClientRunner() {
		m_engine = std::make_unique<Engine::EngineInstance>();
		m_engine->init();

		lastTime = std::chrono::high_resolution_clock::now();

		std::cout << m_engine->getDataModel();
	}

	ClientRunner::~ClientRunner() {

	}

	void ClientRunner::tick() {
		auto currentTime = std::chrono::high_resolution_clock::now();
		std::chrono::duration<float> elapsed = currentTime - lastTime;
		lastTime = currentTime;
		float dt = elapsed.count();

		if (dt > 0.25f) dt = 0.25f;

		m_engine->update(dt);

		if (Engine::Renderer* renderer = m_engine->getRenderer()) {
			renderer->renderFrame(*m_camera);
		}
	}

	void ClientRunner::resetClock() {
		lastTime = std::chrono::high_resolution_clock::now();
	}

	void ClientRunner::shutdown() {
		m_engine->shutdown();
		m_engine.reset();
	}
}