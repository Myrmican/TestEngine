#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
#include <QPushButton>
#include <ui/docks/EditorDock.h>

EditorDock::EditorDock(QString name, QWidget* parent)
	: QDockWidget(name, parent) {
	
	setWindowFlags(Qt::SubWindow);
	setObjectName(name + "Dock");

	setStyleSheet(R"(
        QDockWidget > QWidget {
            background-color: #1b1e26;
        }
        QDockWidget::title {
            background-color: #1e222b;
            color: #9ca3af;
            font-size: 13px;
        }
    )");

	QWidget* titleBar = new QWidget(this);
    titleBar->setStyleSheet(R"(
        QWidget {
            background-color: #1b1e26;
        }
        QLabel {
            color: #9ca3af;
            font-size: 13px;
        }
        QPushButton {
            background-color: transparent;
            border: none;
            color: #9ca3af;
            font-size: 12px;
        }
        QPushButton:hover {
            background-color: rgba(63, 63, 70, 0.4);
            color: rgba(255, 255, 255, 1.0);
        }
    )");

    auto* layout = new QHBoxLayout(titleBar);
    layout->setContentsMargins(8, 4, 4, 4);
    layout->setSpacing(4);

    auto* titleLabel = new QLabel(name, titleBar);
    titleLabel->setAlignment(Qt::AlignCenter);

    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addStretch();

    auto* floatBtn = new QPushButton("❐", titleBar);
    floatBtn->setFixedSize(20, 20);
    QObject::connect(floatBtn, &QPushButton::clicked, this, [this]() {
        setFloating(!isFloating());
        });
    layout->addWidget(floatBtn);

    auto* closeBtn = new QPushButton("✕", titleBar);
    closeBtn->setFixedSize(20, 20);
    QObject::connect(closeBtn, &QPushButton::clicked, this, &QDockWidget::close);
    layout->addWidget(closeBtn);

	setTitleBarWidget(titleBar);
}