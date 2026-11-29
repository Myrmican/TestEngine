#pragma once

class QWidget;
class QToolBar;

namespace Engine {
	class Ribbon;
}

namespace Toolbar {
	QToolBar* create(QWidget* parent);
}