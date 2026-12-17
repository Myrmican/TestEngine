#pragma once

#include <chrono>
#include <memory>
#include <engine/Engine.h>

namespace Engine {
	class Camera;
}

namespace Client {
	class ClientRunner {
	public:
		ClientRunner();
		~ClientRunner();

		void tick();
		void resetClock();

		void shutdown();

	private:
		std::unique_ptr<Engine::EngineInstance> m_engine;
		std::chrono::time_point<std::chrono::high_resolution_clock> lastTime;

		Engine::Camera* m_camera = nullptr;
	};
}