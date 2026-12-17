#include <ui/Toolbar.h>
#include <editor/tools/ToolManager.h>
#include <ui/ribbon/Ribbon.h>
#include <ui/window/MainWindow.h>
#include <ui/menus/MenuManager.h>
#include <QToolBar>
#include <QActionGroup>
#include <QVBoxLayout>
#include <QDialog>
#include <QToolButton>
#include <QLabel>
#include <QWidget>
#include <QScrollArea>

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
                QAction* addGroup = contextMenu->addAction("Add group");

                contextMenu->addSeparator();

                QAction* manageTools = contextMenu->addAction("Manage tools");
                QAction* manageTabs = contextMenu->addAction("Manage tabs");

                contextMenu->addSeparator();

                bool toolbarCollapsed = !mainToolBar->isVisible();

                QAction* collapseToolbar = contextMenu->addAction("Collapse toolbar");
                collapseToolbar->setCheckable(true);
                collapseToolbar->setChecked(toolbarCollapsed);

                auto titleLabels = mainToolBar->findChildren<QLabel*>("StudioToolGroupTitle");
                bool groupNamesVisible = !titleLabels.isEmpty() && !titleLabels.first()->isHidden();

                QAction* toggleGroupNames = contextMenu->addAction("Group names");
                toggleGroupNames->setCheckable(true);
                toggleGroupNames->setChecked(groupNamesVisible);

                QAction* selected = contextMenu->exec(mainToolBar->mapToGlobal(pos));
                if (!selected) return;

                if (selected == manageTools) {
                    QStackedWidget* stack = mainToolBar->findChild<QStackedWidget*>();
                    QWidget* currentPage = stack ? stack->currentWidget() : nullptr;

					ToolManager::openManageTools(mainToolBar, currentPage);
                } else if (selected == addGroup) {

                } else if (selected == manageTabs) {
                    QTabBar* ribbonTabs = mainToolBar->window()->findChild<QTabBar*>("RibbonTabs");
                    openManageTabs(mainToolBar->window(), ribbonTabs);
                } else if (selected == collapseToolbar) {
                    bool shouldCollapse = collapseToolbar->isChecked();
                    mainToolBar->setVisible(!shouldCollapse);
                } else if (selected == toggleGroupNames) {
                    bool show = toggleGroupNames->isChecked();
                    for (QLabel* titleLabel : titleLabels) {
                        titleLabel->setVisible(show);
                    }
                }
            });

        return mainToolBar;
    }

    void openManageTabs(QWidget* parent, QTabBar* ribbonTabs) {
        QDialog dialog(parent);
        dialog.setWindowTitle("Manage tabs");
        dialog.setFixedSize(300, 400);
        dialog.setWindowFlags(Qt::Dialog | Qt::CustomizeWindowHint | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
        dialog.setModal(true);

        QVBoxLayout* layout = new QVBoxLayout(&dialog);
        layout->setContentsMargins(8, 0, 8, 0);
        layout->setSpacing(4);

        dialog.setLayout(layout);

        QScrollArea* scroll = new QScrollArea();
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);

        QWidget* listContainer = new QWidget();
        QVBoxLayout* listLayout = new QVBoxLayout(listContainer);
        listLayout->setContentsMargins(0, 0, 0, 0);
        listLayout->setSpacing(2);
        scroll->setWidget(listContainer);
        layout->addWidget(scroll);

        for (int i = 0; i < ribbonTabs->count(); ++i) {
            QFrame* tabRow = new QFrame();
            tabRow->setObjectName("ToolFrame");

            QHBoxLayout* rowLayout = new QHBoxLayout(tabRow);
            rowLayout->setContentsMargins(16, 12, 16, 12);
            rowLayout->setSpacing(16);

            QCheckBox* checkBox = new QCheckBox();
            checkBox->setChecked(ribbonTabs->isTabVisible(i));

            QLabel* nameLabel = new QLabel(ribbonTabs->tabText(i));
            nameLabel->setObjectName("RowTitle");

            rowLayout->addWidget(checkBox);
            rowLayout->addWidget(nameLabel, 1);

            listLayout->addWidget(tabRow);

            QObject::connect(checkBox, &QCheckBox::toggled, tabRow, [ribbonTabs, i]() {
                ribbonTabs->setTabVisible(i, !ribbonTabs->isTabVisible(i));
                });
        }

        listLayout->addStretch();

        dialog.exec();
    }
}