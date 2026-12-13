#pragma once

namespace Engine {
    class FrameStats {
    public:
        void update(float dt);

        float getFPS() const { return m_fps; }
        float getFrameTime() const { return m_frameTime; }

    private:
        float m_fps = 0.0f;
        float m_frameTime = 0.0f;
    };
}