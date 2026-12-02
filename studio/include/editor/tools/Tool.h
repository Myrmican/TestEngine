#pragma once

#include <QWidget>
#include <QToolButton>
#include <QButtonGroup>
#include <string>
#include <QActionGroup>
#include <QComboBox>

class QToolBar;

namespace Engine {
	class StudioButtonTool : public QToolButton {
		Q_OBJECT

	public:
		explicit StudioButtonTool(QWidget* parent = nullptr, std::string_view name = "Tool", std::string_view description = "Tool");
	};

	class StudioDropdownTool : public QComboBox {
	public:
		explicit StudioDropdownTool(QWidget* parent = nullptr, std::string_view name = "Tool", std::string_view description = "Tool");
	};

	class StudioToolGroup : public QButtonGroup {
		Q_OBJECT

	public:
		explicit StudioToolGroup(QWidget* parent = nullptr, std::string_view name = "");
	};
}