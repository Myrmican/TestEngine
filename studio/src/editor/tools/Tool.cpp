#include <editor/tools/Tool.h>
#include <QString>
#include <QToolBar>
#include <QPalette>
#include <QAbstractItemView>
#include <QListView>
#include <QHBoxLayout>
#include <QPainter>
#include <QLabel>
#include <ui/menus/MenuManager.h>
#include <format>
#include <variant>
#include <iostream>

static void applyComboStyle(QComboBox* comboBox, bool darkMode) {
    QPalette palette = comboBox->palette();

    QColor background;
    QColor hoverBackground;
    QColor textColor;
    QColor borderColor;
    if (darkMode) {
        background = QColor("#242424");
        hoverBackground = QColor("#3a3a3a");
        textColor = QColor("#d8d8d8");
        borderColor = QColor("#383838");
    }

    palette.setColor(QPalette::Window, background);
    palette.setColor(QPalette::Base, background);
    palette.setColor(QPalette::Button, background);
    palette.setColor(QPalette::ButtonText, textColor);
    palette.setColor(QPalette::WindowText, textColor);
    palette.setColor(QPalette::Text, textColor);
    palette.setColor(QPalette::Highlight, hoverBackground);
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::Mid, borderColor);

    comboBox->setPalette(palette);

    if (QAbstractItemView* popupView = comboBox->view()) {
        popupView->setPalette(palette);
        if (QWidget* popupWin = popupView->window()) {
            popupWin->setPalette(palette);
        }
    }
}

static void ConnectToolContextMenu(const auto& tool) {
    tool->setContextMenuPolicy(Qt::CustomContextMenu);

	QObject::connect(tool, &QWidget::customContextMenuRequested, tool, [tool](const QPoint& pos) {
		QMenu* contextMenu = Menu::create(tool);
		QMenu* groupMenu = Menu::create(tool, "Group");
        QAction* removeAction = contextMenu->addAction("Remove");

        QAction* selectedAction = contextMenu->exec(tool->mapToGlobal(pos));
        if (selectedAction == nullptr) return;

		if (selectedAction == removeAction) {
			tool->deleteLater();
		}
		});
}

static void ConnectGroupContextMenu(QWidget* groupWidget) {
    groupWidget->setContextMenuPolicy(Qt::CustomContextMenu);

    QObject::connect(groupWidget, &QWidget::customContextMenuRequested,
        [groupWidget](const QPoint& pos) {
            QMenu* contextMenu = Menu::create(groupWidget);
            QAction* groupAction = contextMenu->addAction("Add tool");
            QAction* removeAction = contextMenu->addAction("Remove tool");

            QAction* selectedAction = contextMenu->exec(groupWidget->mapToGlobal(pos));
            if (selectedAction == nullptr) return;

            if (selectedAction == groupAction) {

            }
            else if (selectedAction == removeAction) {
                groupWidget->deleteLater();
            }
        });
}

namespace Engine {
    StudioButtonTool::StudioButtonTool(QWidget* parent, std::string_view name, std::string_view description, const QString shortcut)
        : QToolButton(parent), name(std::string(name)) {
        setFixedSize(64, 64);

        QPixmap pm(18, 18);
        pm.fill(Qt::transparent);
        setIcon(QIcon(pm));
        setIconSize(QSize(18, 18));

        setFont(QFont("Inter", 8, 500));

        QString fullText = QString::fromUtf8(name.data(), name.size());
        QString elided = fontMetrics().elidedText(fullText, Qt::ElideRight, width() - 8);
        setText(elided);

        setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        setFocusPolicy(Qt::NoFocus);
        setCheckable(true);

		const QString tooltipText = QString::fromStdString(std::format(
            "<table width='100%' cellspacing='0' cellpadding='0' style='color: #ffffff;'>"
            "  <tr>"
            "    <td align='left' style='padding-top: 0px;'><b>{}</b></td>"
            "    <td align='right' style='padding-top: 0px; padding-left: 12px; color: #ffffff;'>{}</td>"
            "  </tr>"
            "</table>"
            "<p style='margin-top: 0px; margin-bottom: 0; color: #ffffff;'>{}</p>",
        name, shortcut.toStdString(), description));

        setToolTip(tooltipText);
		setShortcut(shortcut);

        ConnectToolContextMenu(this);
    }

    StudioDropdownTool::StudioDropdownTool(QWidget* parent, std::string_view name, std::string_view description, const QString shortcut)
        : QComboBox(parent), name(std::string(name)) {
        setFixedSize(84, 28);
        setIconSize(QSize(20, 20));
        setFont(QFont("Inter", 8, QFont::Medium));

        auto* listView = new QListView(this);
        listView->setMouseTracking(true);
        listView->setFrameShape(QFrame::NoFrame);
        setView(listView);

        listView->setStyleSheet(
            "QListView {"
            "   background-color: rgb(30, 30, 30)"
            "}"
        );

        applyComboStyle(this, true);

        const QString tooltipText = QString::fromStdString(std::format(
            "<table width='100%' cellspacing='0' cellpadding='0' style='color: #ffffff;'>"
            "  <tr>"
            "    <td align='left' style='padding-top: 0px;'><b>{}</b></td>"
            "    <td align='right' style='padding-top: 0px; padding-left: 12px; color: #ffffff;'>{}</td>"
            "  </tr>"
            "</table>"
            "<p style='margin-top: 0px; margin-bottom: 0; color: #ffffff;'>{}</p>",
            name, shortcut.toStdString(), description));

        setToolTip(tooltipText);

        ConnectToolContextMenu(this);
    }

    StudioToolGroup::StudioToolGroup(QWidget* parent, std::string_view name)
        : QWidget(parent)
    {
        QString qName = QString::fromUtf8(name.data(), static_cast<int>(name.size()));
        setObjectName(qName);

        m_buttonGroup = new QButtonGroup(this);
        m_buttonGroup->setExclusive(false);

        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(4, 4, 4, 0);
        mainLayout->setSpacing(0);

        m_layout = new QHBoxLayout();
        m_layout->setContentsMargins(0, 0, 0, 0);
        m_layout->setSpacing(8);

        auto* titleLabel = new QLabel(qName, this);
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setObjectName("StudioToolGroupTitle");
		titleLabel->setStyleSheet("QLabel { font-size: 8pt; color: rgba(156, 163, 175, 1.0); }");

        mainLayout->addLayout(m_layout);
        mainLayout->addWidget(titleLabel);

        connect(m_buttonGroup, &QButtonGroup::buttonClicked, this, [this](QAbstractButton* clickedButton) {
            if (clickedButton->isChecked()) {
                for (QAbstractButton* btn : m_buttonGroup->buttons()) {
                    if (btn != clickedButton) {
                        btn->setChecked(false);
                    }
                }
            }
            });

        setContextMenuPolicy(Qt::CustomContextMenu);
        connect(this, &QWidget::customContextMenuRequested, this,
            [this](const QPoint& pos) {
                QMenu* contextMenu = Menu::create(this);
                QAction* addAction = contextMenu->addAction("Add tool");
                QAction* removeAction = contextMenu->addAction("Remove tool");

                QAction* selected = contextMenu->exec(mapToGlobal(pos));
                if (!selected) return;

                if (selected == addAction) {
                    // TODO
                } else if (selected == removeAction) {
                    deleteLater();
                }
            });
    }

    void StudioToolGroup::addTool(QAbstractButton* button) {
        button->setParent(this);
        m_buttonGroup->addButton(button);
        m_layout->addWidget(button);
    }
}