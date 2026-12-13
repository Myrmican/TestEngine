#pragma comment(lib, "dwmapi.lib")

#include <QApplication>
#include <QFile>
#include <QWindow>
#include <QMainWindow>
#include <QMenuBar>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QStackedWidget>
#include <QWidgetAction>
#include <QComboBox>
#include <QUrl>
#include <QVBoxLayout>
#include <QShortcut>
#include <QWKWidgets/widgetwindowagent.h>
#include <editor/Scene.h>
#include <ui/window/MainWindow.h>
#include <ui/window/hub/MainMenu.h>
#include <ui/menus/FileMenu.h>
#include <ui/menus/PluginsMenu.h>
#include <ui/menus/HelpMenu.h>
#include <ui/menus/ViewMenu.h>
#include <ui/menus/EditMenu.h>
#include <ui/menus/TestMenu.h>
#include <ui/menus/WindowMenu.h>
#include <ui/menus/SoftwareStatus.h>
#include <ui/menus/MenuManager.h>

#ifdef Q_OS_WIN
#include <dwmapi.h>
#include <windows.h>
#endif

QIcon makeRoundIcon(const QIcon& originalIcon, int size) {
    QPixmap srcPixmap = originalIcon.pixmap(originalIcon.actualSize(QSize(512, 512)));
    QPixmap squarePixmap = srcPixmap.scaled(size, size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

    QPixmap targetPixmap(size, size);
    targetPixmap.fill(Qt::transparent);

    QPainter painter(&targetPixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    QPainterPath path;
    path.addEllipse(0, 0, size, size);
    painter.setClipPath(path);
    painter.drawPixmap(0, 0, squarePixmap);

    return QIcon(targetPixmap);
}

static void createLeftDropdownsMain(QMenuBar* menuBar, MainWindow* window, QStackedWidget* workspaceStack, QWidget* editorPage) {
    new FileMenu(menuBar, window, workspaceStack, editorPage);
    new PluginsMenu(menuBar);
    new HelpMenu(menuBar);
}

static void createLeftDropdownsEditor(QMenuBar* menuBar, MainWindow* window, QStackedWidget* workspaceStack, QWidget* editorPage) {
    new FileMenu(menuBar, window, workspaceStack, editorPage);
    new EditMenu(menuBar);
    new ViewMenu(menuBar, window);
    new PluginsMenu(menuBar);
    new TestMenu(menuBar);
    new WindowMenu(menuBar);
    new HelpMenu(menuBar);
}

namespace Window {
    void initialize(MainWindow* window, QApplication& app) {
        auto* agent = new QWK::WidgetWindowAgent(window);
        agent->setup(window);

        auto* titleBarPanel = new QWidget(window);
        titleBarPanel->setObjectName("TitleBarPanel");
        titleBarPanel->setFixedHeight(30);

        auto* titleLayout = new QGridLayout(titleBarPanel);
        titleLayout->setContentsMargins(0, 0, 0, 0);
        titleLayout->setSpacing(0);
        titleLayout->setColumnStretch(0, 1);
        titleLayout->setColumnStretch(1, 0);
        titleLayout->setColumnStretch(2, 1);

        auto* leftLayout = new QHBoxLayout();
        leftLayout->setContentsMargins(30, 0, 0, 0);
        leftLayout->setSpacing(0);
        titleLayout->addLayout(leftLayout, 0, 0, Qt::AlignLeft | Qt::AlignVCenter);

        auto* rightLayout = new QHBoxLayout();
        rightLayout->setContentsMargins(0, 0, 0, 0);
        rightLayout->setSpacing(0);
        titleLayout->addLayout(rightLayout, 0, 2, Qt::AlignRight | Qt::AlignVCenter);

        auto* workspaceStack = new QStackedWidget(window);

        QWidget* homePage = new QWidget(workspaceStack);
        homePage->setObjectName("HomePage");
        workspaceStack->addWidget(homePage);

        auto* editorPage = new QWidget(workspaceStack);
        workspaceStack->addWidget(editorPage);

        auto* leftMenuToolBars = new QStackedWidget(titleBarPanel);
        leftLayout->addWidget(leftMenuToolBars, 0, Qt::AlignVCenter);

        auto createSubMenuBar = [&](auto setupFunc) {
            auto* menuBar = new QMenuBar(leftMenuToolBars);
            menuBar->setObjectName("TitleMenuBar");
            menuBar->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);
            setupFunc(menuBar, window, workspaceStack, editorPage);
            leftMenuToolBars->addWidget(menuBar);
            agent->setHitTestVisible(menuBar, true);
            };

        createSubMenuBar(createLeftDropdownsMain);
        createSubMenuBar(createLeftDropdownsEditor);

        QComboBox* sceneSwitcher = Engine::createSceneSwitcher(titleBarPanel);
        titleLayout->addWidget(sceneSwitcher, 0, 1, Qt::AlignCenter);
        sceneSwitcher->setVisible(false);

        QObject::connect(workspaceStack, &QStackedWidget::currentChanged, leftMenuToolBars, &QStackedWidget::setCurrentIndex);

        auto* rightMenuBar = new QMenuBar(titleBarPanel);
        rightMenuBar->setObjectName("TitleMenuBar");
        rightMenuBar->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);

        QMenu* softwareStatus = new SoftwareStatus(rightMenuBar);

        rightMenuBar->addMenu(QIcon(":/assets/icons/bell.png"), "");

        QMenu* userProfileMenu = Menu::create(rightMenuBar, makeRoundIcon(QIcon(":/assets/icons/profileTest.png"), 30));
        userProfileMenu->setObjectName("UserProfileMenu");
        userProfileMenu->addAction("Add account");
        userProfileMenu->addAction("Log out");

        rightMenuBar->addMenu(userProfileMenu);

        rightLayout->addWidget(rightMenuBar, 0, Qt::AlignVCenter);

        QFont sysIconFont("Segoe Fluent Icons", 10, QFont::Thin);
        auto createSysBtn = [&](const QString& text, const QString& objName, QWK::WindowAgentBase::SystemButton type) {
            auto* btn = new QPushButton(text, titleBarPanel);
            btn->setObjectName(objName);
            btn->setFont(sysIconFont);
            btn->setFixedSize(43, 30);
            rightLayout->addWidget(btn, 0, Qt::AlignVCenter);
            agent->setSystemButton(type, btn);
            return btn;
            };

        auto* minBtn = createSysBtn("\uE921", "minButton", QWK::WindowAgentBase::Minimize);
        auto* maxBtn = createSysBtn("\uE923", "maxButton", QWK::WindowAgentBase::Maximize);
        auto* closeBtn = createSysBtn("\uE8BB", "closeButton", QWK::WindowAgentBase::Close);

        QObject::connect(minBtn, &QPushButton::clicked, window, &QMainWindow::showMinimized);
        QObject::connect(maxBtn, &QPushButton::clicked, [window, maxBtn]() {
            if (window->isFullScreen()) {
                window->showMaximized();
            } else if (window->isMaximized()) {
                window->showNormal();
            } else {
                window->showMaximized();
            }
            });
        QObject::connect(closeBtn, &QPushButton::clicked, window, &QMainWindow::close);

        if (QWindow* nativeWindow = window->windowHandle()) {
            QObject::connect(nativeWindow, &QWindow::windowStateChanged, maxBtn, [maxBtn](Qt::WindowState state) {
                if (state & Qt::WindowMaximized) {
                    maxBtn->setText("\uE923");
                } else {
                    maxBtn->setText("\uE922");
                }
                });
        }

        auto* fullscreenShortcut = new QShortcut(QKeySequence::FullScreen, window);
        QObject::connect(fullscreenShortcut, &QShortcut::activated, window, [window]() {
            if (window->isFullScreen()) {
                if (window->isMaximized()) {
                    window->showMaximized();
                } else {
                    window->showNormal();
                }
            } else {
                window->showFullScreen();
            }
            });

        leftMenuToolBars->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);

        window->setMenuWidget(titleBarPanel);
        window->setCentralWidget(workspaceStack);

        agent->setTitleBar(titleBarPanel);
        agent->setHitTestVisible(leftMenuToolBars, true);
        agent->setHitTestVisible(rightMenuBar, true);
        agent->setHitTestVisible(minBtn, true);
        agent->setHitTestVisible(maxBtn, true);
        agent->setHitTestVisible(closeBtn, true);
        agent->setHitTestVisible(sceneSwitcher, true);

        MainMenu::initialize(window, workspaceStack, homePage, editorPage);

        if (QFile file(":/style.qss"); file.open(QFile::ReadOnly | QFile::Text)) {
            app.setStyleSheet(QTextStream(&file).readAll());
        }
    }
}