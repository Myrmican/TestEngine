class QWidget;
class MainWindow;
class Project;
class EngineViewport;

namespace Engine {
	class EditorWindow {
	public:
		EditorWindow(Project* project, QWidget* editorPageContainer, MainWindow* mainWindow);

		EngineViewport* getViewport() const { return m_viewport; }

	private:
		EngineViewport* m_viewport = nullptr;
	};
}