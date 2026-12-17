#pragma once

class QWidget;
class QToolBar;
class QTabBar;

namespace Engine {
	class Ribbon;
}

namespace Toolbar {
	QToolBar* create(QWidget* parent);
	void openManageTabs(QWidget* parent, QTabBar* ribbonTabs);
}