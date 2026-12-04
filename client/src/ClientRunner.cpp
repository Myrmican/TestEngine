#include <client/ClientRunner.h>

namespace Client {
	ClientRunner::ClientRunner() {
		m_engine = std::make_unique<Engine::EngineInstance>();
		m_engine->init();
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
	}

	void ClientRunner::resetClock() {
		lastTime = std::chrono::high_resolution_clock::now();
	}

	void ClientRunner::shutdown() {
		m_engine->shutdown();
		m_engine.reset();
	}
}