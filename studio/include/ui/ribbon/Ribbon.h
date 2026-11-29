#pragma once

#include <QFrame>

class MainWindow;
class QToolBar;
class QWidget;

namespace Engine {
	class Ribbon : public QFrame {
	public:
		QToolBar* toolbar;
		QToolBar* ribbonToolbar;

		Ribbon(QWidget* parent);
	};
}