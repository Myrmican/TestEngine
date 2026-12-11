#include <editor/tools/Tool.h>
#include <editor/tools/ToolManager.h>
#include <editor/tools/PlayTool.h>
#include <editor/tools/ToggleWireframe.h>
#include <editor/tools/Static.h>
#include <editor/tools/transform/SelectTool.h>
#include <editor/tools/transform/MoveTool.h>
#include <editor/tools/transform/ScaleTool.h>
#include <editor/tools/transform/RotateTool.h>
#include <QMenu>
#include <QHBoxLayout>
#include <QWidget>

static void addSeparator(QHBoxLayout* layout) {
	QFrame* separator = new QFrame();
	separator->setFrameShape(QFrame::VLine);
	separator->setFrameShadow(QFrame::Sunken);
	layout->addWidget(separator);
}

namespace ToolManager {
    QWidget* createTools(QStackedWidget* parent, std::string tabName) {
        QWidget* pageWidget = new QWidget(parent);

        QHBoxLayout* layout = new QHBoxLayout(pageWidget);
        layout->setContentsMargins(4, 2, 4, 2);
        layout->setSpacing(4);

        if (tabName == "Home") {
            Engine::StudioToolGroup* transformTools = new Engine::StudioToolGroup(parent, "Transform");

            auto* selectTool = new Engine::Tools::Select(pageWidget);
            auto* moveTool = new Engine::Tools::Move(pageWidget);
            auto* scaleTool = new Engine::Tools::Scale(pageWidget);
            auto* rotateTool = new Engine::Tools::Rotate(pageWidget);

            transformTools->addButton(selectTool);
            transformTools->addButton(moveTool);
            transformTools->addButton(scaleTool);
            transformTools->addButton(rotateTool);

            layout->addWidget(selectTool);
            layout->addWidget(moveTool);
            layout->addWidget(scaleTool);
            layout->addWidget(rotateTool);

			addSeparator(layout);

            layout->addWidget(new Engine::Tools::Play(pageWidget));
            layout->addWidget(new Engine::Tools::Wireframe(pageWidget));
            layout->addWidget(new Engine::Tools::Static(pageWidget));

            layout->addStretch();
		} else if (tabName == "Test") {
            layout->addWidget(new Engine::Tools::Play(pageWidget));
			layout->addStretch();
		}

        return pageWidget;
    }
}