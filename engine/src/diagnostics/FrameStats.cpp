#include <diagnostics/FrameStats.h>

namespace Engine {
	void FrameStats::update(float dt) {
		m_frameTime = dt;
		m_fps = 1.0f / dt;
	}
}