#pragma once

#include <vector>
#include <string>
#include <QStackedWidget>
#include <QEvent>
#include <QCheckBox>
#include <editor/tools/Tool.h>

namespace ToolManager {
    QWidget* createTools(QStackedWidget* parent, std::string tabName);
    QToolButton* createQuickTool(const QString& objectName, QWidget* parent = nullptr);
}