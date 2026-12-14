#include <ui/Toolbar.h>
#include <editor/tools/ToolManager.h>
#include <ui/ribbon/Ribbon.h>
#include <ui/window/MainWindow.h>
#include <ui/menus/MenuManager.h>
#include <QToolBar>
#include <QActionGroup>
#include <QVBoxLayout>
#include <QToolButton>
#include <QLabel>
#include <QWidget>

namespace Toolbar {
    QToolBar* create(QWidget* parent) {
        QToolBar* mainToolBar = new QToolBar("Main Toolbar", parent);
        mainToolBar->setMinimumHeight(50);
        mainToolBar->setContentsMargins(0, 0, 0, 0);
        mainToolBar->setMovable(false);
        mainToolBar->setIconSize(QSize(18, 18));
        mainToolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        mainToolBar->setContextMenuPolicy(Qt::PreventContextMenu);
        
        mainToolBar->setStyleSheet(
            "QToolBar {"
            "   border: none;"
			"   background-color: #1e222b;"
            "   padding: 0px;"
            "   spacing: 0px;"
            "}"
            "QToolBar::separator {"
            "    background-color: #2d323f;"
            "    width: 1px;"
            "    margin: 6px 6px;"
            "}"
            "QToolButton {"
            "   color: rgba(156, 163, 175, 1.0);"
            "   background: transparent;"
            "   border: 1px solid transparent;"
            "   border-radius: 4px;"
            "   padding: 4px;"
            "}"
            "QToolButton:hover {"
            "   background-color: rgba(63, 63, 70, 0.4);"
            "   color: rgba(255, 255, 255, 1.0);"
            "}"
            "QToolButton:checked {"
            "    background-color: rgba(59, 130, 246, 0.2);"
            "}"
            "QToolButton:checked:hover {"
            "    background-color: rgba(59, 130, 246, 0.3);"
            "    color: rgba(96, 165, 250, 1.0);"
            "}"
        );

        mainToolBar->setContextMenuPolicy(Qt::CustomContextMenu);
        QObject::connect(mainToolBar, &QWidget::customContextMenuRequested, mainToolBar,
            [mainToolBar](const QPoint& pos) {
                QMenu* contextMenu = Menu::create(mainToolBar);
                QAction* manageTools = contextMenu->addAction("Manage tools");
                QAction* addGroup = contextMenu->addAction("Add group");

                contextMenu->addSeparator();

                QAction* manageTabs = contextMenu->addAction("Manage tabs");

                contextMenu->addSeparator();

                auto titleLabels = mainToolBar->findChildren<QLabel*>("StudioToolGroupTitle");
                bool groupNamesVisible = !titleLabels.isEmpty() && titleLabels.first()->isVisible();

                QAction* toggleGroupNames = contextMenu->addAction("Group names");
                toggleGroupNames->setCheckable(true);
                toggleGroupNames->setChecked(groupNamesVisible);

                QAction* selected = contextMenu->exec(mainToolBar->mapToGlobal(pos));
                if (!selected) return;

                if (selected == manageTools) {
                    QStackedWidget* stack = mainToolBar->findChild<QStackedWidget*>();
                    QWidget* currentPage = stack ? stack->currentWidget() : nullptr;

					ToolManager::openAddTools(mainToolBar, currentPage);
                } else if (selected == addGroup) {

                } else if (selected == manageTabs) {

                } else if (selected == toggleGroupNames) {
                    bool show = toggleGroupNames->isChecked();
                    for (QLabel* titleLabel : titleLabels) {
                        titleLabel->setVisible(show);
                    }
                }
            });

        return mainToolBar;
    }
}