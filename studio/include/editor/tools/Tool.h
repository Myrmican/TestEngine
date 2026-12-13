#pragma once

#include <QWidget>
#include <QToolButton>
#include <QButtonGroup>
#include <string>
#include <QActionGroup>
#include <QComboBox>

class QToolBar;
class QHBoxLayout;

namespace Engine {
	class StudioButtonTool : public QToolButton {
		Q_OBJECT

	public:
		std::string name;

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

		void addTool(QAbstractButton* button);
	private:
		QButtonGroup* m_buttonGroup;
		QHBoxLayout* m_layout;
	};
}