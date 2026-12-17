#include <ui/menus/MenuManager.h>
#include <editor/tools/ToolManager.h>
#include <ui/Toolbar.h>
#include <ui/ribbon/Ribbon.h>
#include <ui/ribbon/RibbonStats.h>
#include <ui/window/MainWindow.h>
#include <engine/datamodel/Instance.h>
#include <engine/serialization/PlaceDeserializer.h>
#include <QWidget>
#include <QMenu>
#include <QFrame>
#include <QStackedWidget>
#include <QTabBar>
#include <QHBoxLayout>
#include <QLabel>
#include <QSignalBlocker>
#include <QSizePolicy>
#include <QComboBox>
#include <QListView>
#include <QLineEdit>
#include <QPushButton>
#include <QToolBar>
#include <QFormLayout>
#include <algorithm>
#include <vector>

std::vector<std::string> ribbonTabNames = { "Home", "Model", "Avatar", "Test", "Plugins", "Script", "UI" };

static void ConnectContextMenu(QWidget* ribbonBar, QTabBar* ribbonTabs, MainWindow* window, QWidget* statsWidget, QToolBar* toolbar) {
    QObject::connect(ribbonBar, &QWidget::customContextMenuRequested,
        [ribbonBar, ribbonTabs, statsWidget, window, toolbar](const QPoint& pos) {
            QPoint tabBarPos = ribbonBar->mapFrom(ribbonBar, pos);

            QMenu* contextMenu = Menu::create(window);

            int index = ribbonTabs->tabAt(tabBarPos);

            if (index != -1) {
				QMenu* tabMenu = Menu::create(ribbonTabs);
                //tabMenu->addAction("Rename tab");
                tabMenu->addAction("Hide tab", [ribbonTabs, index]() {
                    ribbonTabs->setTabVisible(index, false);
                });

                QAction* selectedAction = tabMenu->exec(ribbonBar->mapToGlobal(pos));

            } else {
                QMenu* ribbonStats = Engine::RibbonStats::createStatsToggleMenu(contextMenu, statsWidget);
                contextMenu->addMenu(ribbonStats);

                contextMenu->addSeparator();

                QAction* manageTabs = contextMenu->addAction("Manage tabs");

                contextMenu->addSeparator();

                bool toolbarCollapsed = !toolbar->isVisible();

                QAction* collapseToolbar = contextMenu->addAction("Collapse toolbar");
                collapseToolbar->setCheckable(true);
                collapseToolbar->setChecked(toolbarCollapsed);

                auto titleLabels = toolbar->findChildren<QLabel*>("StudioToolGroupTitle");
                bool groupNamesVisible = !titleLabels.isEmpty() && !titleLabels.first()->isHidden();

                QAction* toggleGroupNames = contextMenu->addAction("Group names");
                toggleGroupNames->setCheckable(true);
                toggleGroupNames->setChecked(groupNamesVisible);

                QAction* selectedAction = contextMenu->exec(ribbonBar->mapToGlobal(pos));

                if (selectedAction == manageTabs) {
                    Toolbar::openManageTabs(window, ribbonTabs);
                } else if (selectedAction == collapseToolbar) {
                    bool shouldCollapse = collapseToolbar->isChecked();
                    toolbar->setVisible(!shouldCollapse);
                } else if (selectedAction == toggleGroupNames) {
                    bool show = toggleGroupNames->isChecked();
                    for (QLabel* titleLabel : titleLabels) {
                        titleLabel->setVisible(show);
                    }
                }
            }
        }
    );
}

static QWidget* setupStats(QWidget* parent) {
    QWidget* statsContainer = new QWidget(parent);
    statsContainer->setObjectName("RibbonStats");

    QHBoxLayout* statsLayout = new QHBoxLayout(statsContainer);
    statsLayout->setContentsMargins(8, 8, 30, 8);
    statsLayout->setSpacing(16);
    statsLayout->setObjectName("RibbonStatsLayout");

    statsContainer->setStyleSheet(
        "#RibbonStats QLabel {"
        "    color: #cccccc;"
        "    font-size: 13px;"
        "}"
        "#RibbonStats QLabel[role=\"value\"] {"
        "    color: #ffffff;"
        "    font-weight: bold;"
        "}"
    );

    return statsContainer;
};

static QWidget* setupQuickActions(QWidget* parent) {
	QWidget* actionsContainer = new QWidget(parent);
	actionsContainer->setObjectName("RibbonQuickActions");

    QHBoxLayout* actionsLayout = new QHBoxLayout(actionsContainer);
    actionsLayout->setContentsMargins(8, 8, 8, 8);
    actionsLayout->setSpacing(16);

    /*QWidget* playAction = ToolManager::createQuickTool("Play", actionsContainer);
	actionsLayout->addWidget(playAction);*/

    return actionsContainer;
}

namespace Engine {
    Ribbon::Ribbon(QWidget* parent) : QFrame(parent) {
        setObjectName("RibbonFrame");
        setStyleSheet("QFrame { background-color: #101218; }");
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        setContextMenuPolicy(Qt::CustomContextMenu);

        QToolBar* ribbonToolBar = new QToolBar("RibbonToolBar", parent);
        ribbonToolBar->setMovable(false);
        ribbonToolBar->setFloatable(false);
        ribbonToolBar->toggleViewAction()->setVisible(false);
        ribbonToolBar->addWidget(this);

        ribbonToolbar = ribbonToolBar;

        QTabBar* ribbonTabs = new QTabBar(this);
        ribbonTabs->setObjectName("RibbonTabs");
        ribbonTabs->setDrawBase(false);
        ribbonTabs->setElideMode(Qt::ElideRight);
        ribbonTabs->setUsesScrollButtons(false);
        ribbonTabs->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        ribbonTabs->setExpanding(false);
        ribbonTabs->setFixedHeight(32);

        ribbonTabs->setStyleSheet(
            "QTabBar {"
            "    background: transparent;"
            "    border: none;"
            "    outline: none;"
            "}"
            "QTabBar::tab {"
            "   background: transparent;"
            "   color: #9ca3af;"
            "   height: 32px;"
            "   min-width: 36px;"
            "   padding: 0 16px;"
            "   margin-right: 2px;"
            "   border-top-left-radius: 5px;"
            "   border-top-right-radius: 5px;"
            //"   border-top: 2px solid transparent;"
            "}"
            "QTabBar::tab:hover {"
            "   background-color: #252525;"
            "   color: #cccccc;"
            "   border-top-left-radius: 5px;"
            "   border-top-right-radius: 5px;"
            "}"
            "QTabBar::tab:selected {"
            "   background-color: #1e222b;"
            "   color: #ffffff;"
            "   font-weight: 750;"
            //"   border-top: 2px solid #3b82f6;"
            "   border-top-left-radius: 5px;"
            "   border-top-right-radius: 5px;"
            "}"
        );

        QStackedWidget* ribbonStack = new QStackedWidget(this);
        ribbonStack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        QWidget* statsWidget = setupStats(this);
        QWidget* quickActions = setupQuickActions(this);

        QHBoxLayout* topLayout = new QHBoxLayout();
        topLayout->setContentsMargins(8, 4, 8, 0);
        topLayout->setSpacing(16);
        topLayout->addWidget(ribbonTabs);
        topLayout->addWidget(quickActions);
        topLayout->addStretch();
        topLayout->addWidget(statsWidget);

        for (const auto& tabName : ribbonTabNames) {
            QWidget* pageWidget = ToolManager::createTools(ribbonStack, tabName);
            ribbonStack->addWidget(pageWidget);
            ribbonTabs->addTab(QString::fromStdString(tabName));
        }

        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(0, 0, 0, 0);
        mainLayout->setSpacing(0);
        mainLayout->addLayout(topLayout);
        setLayout(mainLayout);

        toolbar = Toolbar::create(parent);
        toolbar->addWidget(ribbonStack);

        auto* mainWindow = qobject_cast<MainWindow*>(parent->window());

        mainWindow->addToolBar(Qt::TopToolBarArea, ribbonToolbar);
        mainWindow->addToolBarBreak(Qt::TopToolBarArea);
        mainWindow->addToolBar(Qt::TopToolBarArea, toolbar);

        ConnectContextMenu(this, ribbonTabs, mainWindow, statsWidget, toolbar);

        QObject::connect(ribbonTabs, &QTabBar::currentChanged,
            ribbonStack, &QStackedWidget::setCurrentIndex);

        QObject::connect(ribbonTabs, &QTabBar::tabBarDoubleClicked, [this](int index) {
            toolbar->setVisible(!toolbar->isVisible());
            });
    }
}