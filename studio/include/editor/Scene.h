#pragma once

#include <vector>
#include <string>

class QComboBox;
class QWidget;

namespace Engine {
	QComboBox* createSceneSwitcher(QWidget* parent);
	void updateSceneSwitcher(QComboBox* switcher);
}