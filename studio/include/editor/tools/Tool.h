#pragma once

#include <QWidget>
#include <QToolButton>
#include <QButtonGroup>
#include <QActionGroup>
#include <QComboBox>
#include <QCheckBox>
#include <QPointer>
#include <QEvent>
#include <string>
#include <memory>

class QToolBar;
class QHBoxLayout;
class QFrame;

namespace Engine {
    class StudioToolGroup;
	class StudioButtonTool : public QToolButton {
		Q_OBJECT

	public:
		std::string name;
        QPointer<StudioToolGroup> group = nullptr;

		explicit StudioButtonTool(QWidget* parent = nullptr, std::string_view name = "Tool", std::string_view description = "Tool", const QString shortcut = "");
	};

	class StudioDropdownTool : public QComboBox {
	public:
		std::string name;

		explicit StudioDropdownTool(QWidget* parent = nullptr, std::string_view name = "Tool", std::string_view description = "Tool", const QString shortcut = "");
	};

	class StudioToolGroup : public QWidget {
		Q_OBJECT

	public:
		explicit StudioToolGroup(QWidget* parent = nullptr, std::string_view name = "");

		void addTool(StudioButtonTool* button);
	private:
		QButtonGroup* m_buttonGroup;
		QHBoxLayout* m_layout;
	};
}

namespace ToolManager {
	void openManageTools(QWidget* parent, QWidget* pageWidget);
    QFrame* addSeparator(QHBoxLayout* layout, int index = -1);

    class RowClickFilter : public QObject {
    public:
        RowClickFilter(QCheckBox* box, QObject* parent) : QObject(parent), box(box) {}
    protected:
        bool eventFilter(QObject* obj, QEvent* event) override {
            if (event->type() == QEvent::MouseButtonRelease) {
                box->toggle();
                return true;
            }
            return QObject::eventFilter(obj, event);
        }
    private:
        QCheckBox* box;
    };

	using ToolPointer = Engine::StudioButtonTool*;
	using FactoryFunc = std::function<ToolPointer(QWidget*)>;

    inline auto& getToolRegistry() {
        static struct {
            std::vector<std::string> tools;
            std::unordered_map<std::string, FactoryFunc> factories;
        } registry;
        return registry;
    }

    inline std::vector<std::string>& getTools() {
        return getToolRegistry().tools;
    }

    inline ToolPointer createTool(const std::string& className, QWidget* parent = nullptr) {
		auto& factories = getToolRegistry().factories;
        auto iterator = factories.find(className);
        if (iterator == factories.end()) return nullptr;

        return iterator->second(parent);
    }

    struct ToolHelper {
        ToolHelper(
            const std::string& className,
            FactoryFunc factory
        ) {
            auto& reg = getToolRegistry();
            reg.tools.push_back(className);

            if (factory) {
                reg.factories[className] = factory;
            }
        }
    };
}

#define STUDIO_TOOL(className) \
	inline const ::ToolManager::ToolHelper tool_##className( \
		#className, \
		[](QWidget* parent) -> ::ToolManager::ToolPointer { \
			return new className(parent); \
		} \
	)