#include "editor/EngineViewport.h"
#include <engine/rendering/Renderer.h>
#include <project/Project.h>
#include <services/world/World.h>
#include <QShowEvent>
#include <QResizeEvent>
#include <QTimer>
#include <iostream>

EngineViewport::EngineViewport(QWidget* parent, Project* project)
    : QWidget(parent), m_project(project)
{
    setAttribute(Qt::WA_DontCreateNativeAncestors);
    setAttribute(Qt::WA_PaintOnScreen);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setMinimumSize(320, 240);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &EngineViewport::renderFrame);

    if (project && project->getEngine() && project->getEngine()->getProvider())
        m_world = project->getEngine()->getProvider()->getService<Engine::World>();
}

EngineViewport::~EngineViewport() {
    if (m_timer) m_timer->stop();

    if (m_renderer) {
        m_renderer = nullptr;
    }

    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
}

void EngineViewport::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);

    if (m_window) return;

    setAttribute(Qt::WA_NativeWindow);

    if (!m_window && initGpu())
        m_timer->start(16); // roughly 60 fps
}

void EngineViewport::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);

    if (m_window)
        SDL_SetWindowSize(m_window, event->size().width(), event->size().height());
}

bool EngineViewport::initGpu() {
    if (!m_project || !m_project->getEngine()) return false;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    SDL_PropertiesID props = SDL_CreateProperties();
#if defined(Q_OS_WIN)
    SDL_SetPointerProperty(props, SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER,
        reinterpret_cast<void*>(winId()));
#elif defined(Q_OS_MACOS)
    SDL_SetPointerProperty(props, SDL_PROP_WINDOW_CREATE_COCOA_VIEW_POINTER,
        reinterpret_cast<void*>(winId()));
#else
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X11_WINDOW_NUMBER,
        static_cast<Sint64>(winId()));
#endif
    m_window = SDL_CreateWindowWithProperties(props);
    SDL_DestroyProperties(props);

    if (!m_window) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return false;
    }

    m_renderer = m_project->getEngine()->getRenderer();
    if (!m_renderer || !m_renderer->init(m_window)) {
        m_renderer = nullptr;
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
        return false;
    }

    return true;
}

void EngineViewport::renderFrame() {
    if (!m_renderer || !m_world) return;

    Engine::Camera* camera = m_world->getCurrentCamera();
    if (!camera) return;

    m_renderer->renderFrame(*camera);
}