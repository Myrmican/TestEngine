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
	separator->setStyleSheet("QFrame { background-color: #2d323f; }");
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

            transformTools->addTool(selectTool);
            transformTools->addTool(moveTool);
            transformTools->addTool(scaleTool);
            transformTools->addTool(rotateTool);

            layout->addWidget(transformTools);

			addSeparator(layout);
            
            //When changing to an actual loop, tools without a group will be asigned to a group with no name
            Engine::StudioToolGroup* miscGroup = new Engine::StudioToolGroup(parent);

            miscGroup->addTool(new Engine::Tools::Play(pageWidget));
            miscGroup->addTool(new Engine::Tools::Wireframe(pageWidget));
            miscGroup->addTool(new Engine::Tools::Static(pageWidget));

            layout->addWidget(miscGroup);

            layout->addStretch();
		} else if (tabName == "Test") {
            layout->addWidget(new Engine::Tools::Play(pageWidget));
			layout->addStretch();
		}

        return pageWidget;
    }
}