#include <editor/tools/Tool.h>
#include <editor/tools/ToolManager.h>
#include <editor/tools/PlayTool.h>
#include <editor/tools/ToggleWireframe.h>
#include <editor/tools/Static.h>
#include <editor/tools/Import.h>
#include <editor/tools/transform/SelectTool.h>
#include <editor/tools/transform/MoveTool.h>
#include <editor/tools/transform/ScaleTool.h>
#include <editor/tools/transform/RotateTool.h>
#include <editor/tools/panels/Assets.h>
#include <QFrame>
#include <QMenu>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QScrollArea>
#include <QPointer>
#include <QCheckBox>
#include <QLineEdit>
#include <vector>
#include <string>
#include <iostream>

namespace ToolManager {
    QWidget* createTools(QStackedWidget* parent, std::string tabName) {
        QWidget* pageWidget = new QWidget(parent);
        pageWidget->setObjectName(QString::fromStdString(tabName) + "Widget");

        QHBoxLayout* layout = new QHBoxLayout(pageWidget);
        layout->setObjectName(QString::fromStdString(tabName) + "Layout");
        layout->setContentsMargins(8, 0, 8, 0);
        layout->setSpacing(4);

        if (tabName == "Home") {
            Engine::StudioToolGroup* transformTools = new Engine::StudioToolGroup(pageWidget, "Transform");

            auto* selectTool = new Engine::Tools::Select(pageWidget);
            auto* moveTool = new Engine::Tools::Move(pageWidget);
            auto* scaleTool = new Engine::Tools::Scale(pageWidget);
            auto* rotateTool = new Engine::Tools::Rotate(pageWidget);

            transformTools->addTool(selectTool);
            transformTools->addTool(moveTool);
            transformTools->addTool(scaleTool);
            transformTools->addTool(rotateTool);

            layout->addWidget(transformTools, 0, Qt::AlignTop);

            addSeparator(layout);

            layout->addWidget(new Engine::Tools::Assets(pageWidget), 0, Qt::AlignTop);
            layout->addWidget(new Engine::Tools::Import(pageWidget), 0, Qt::AlignTop);

            addSeparator(layout);

            layout->addWidget(new Engine::Tools::Wireframe(pageWidget), 0, Qt::AlignTop);
            layout->addWidget(new Engine::Tools::Static(pageWidget), 0, Qt::AlignTop);

            addSeparator(layout);

            layout->addWidget(new Engine::Tools::Play(pageWidget), 0, Qt::AlignTop);

            layout->setContentsMargins(0, 4, 0, 0);
            layout->addStretch();
		} else if (tabName == "Test") {
            layout->addWidget(new Engine::Tools::Play(pageWidget), 0, Qt::AlignTop);
			layout->addStretch();
		}

        return pageWidget;
    }
}