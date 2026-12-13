#include <editor/Scene.h>
#include <project/Project.h>
#include <engine/serialization/PlaceDeserializer.h>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QLabel>
#include <QWidget>
#include <QListView>
#include <QVBoxLayout>
#include <QPushButton>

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

static bool validateSceneCreation(QString sceneName) {
    if (sceneName.length() > 15 || sceneName.length() <= 5) return false;

    return true;
}

namespace Engine {
    QComboBox* createSceneSwitcher(QWidget* parent) {
        QComboBox* switcher = new QComboBox(parent);
		switcher->setObjectName("ProjectSceneSwitcher");
        switcher->setFixedSize(200, 25);
        switcher->setIconSize(QSize(20, 20));
        switcher->setFont(QFont("Inter", 8, 600));
        switcher->setToolTip(
            "<b style='margin-top: 4px; color: #ffffff;'>Current scene</b>"
            "<p style='margin-top: 4px; color: #ffffff;'>"
            "Change the current scene in the editor."
            "</p>"
        );

        switcher->setStyleSheet(
            "QComboBox {"
            "   background-color: #14161c;"
            "   color: rgb(228, 231, 236);"
            "   border: 1px solid rgb(45, 48, 53);"
            "   border-radius: 8px;"
            "   padding: 4px 18px 4px 10px;"
            "}"
            "QComboBox:hover,"
            "QComboBox:on {"
            "   border-color: rgb(65, 70, 78);"
            "}"
            "QComboBox::drop-down {"
            "   subcontrol-origin: padding;"
            "   subcontrol-position: top right;"
            "   width: 24px;"
            "   border: none;"
            "   background: transparent;"
            "}"
            "QComboBox QAbstractItemView {"
            "   background-color: rgb(23, 24, 26);"
            "   color: rgb(156, 163, 175);"
            "   border-radius: 6px;"
            "   padding: 4px;"
            "   outline: none;"
            "   selection-background-color: rgb(37, 39, 43);"
            "   selection-color: rgb(243, 244, 246);"
            "}"
            "QComboBox QAbstractItemView::item {"
            "   min-height: 24px;"
            "   padding: 4px 10px;"
            "}"
            "QComboBox QAbstractItemView::item:last {"
            "   border-bottom: none;"
            "}"
            "QComboBox QAbstractItemView::item:hover {"
            "   background-color: rgb(37, 39, 43);"
            "   color: rgb(243, 244, 246);"
            "}"
            "QComboBox QAbstractItemView::item:selected {"
            "   background-color: rgb(24, 37, 58);"
            "   color: rgb(243, 244, 246);"
            "}"
        );

        applyComboStyle(switcher, true);

        auto* listView = new QListView(switcher);
        listView->setMouseTracking(true);
        listView->setFrameShape(QFrame::NoFrame);
        listView->setFont(QFont("Inter", 8, 500));
        switcher->setView(listView);

        switcher->addItem("Main");

        switcher->insertSeparator(switcher->count());

        switcher->addItem("New scene");

        return switcher;
    }

	void updateSceneSwitcher(QComboBox* switcher) {
		if (!switcher) return;

        switcher->setProperty("previousIndex", switcher->currentIndex());

        QWidget* top = switcher->window()->findChild<QWidget*>("ProjectEditorTopWidget");
        if (top == nullptr) return;

        Project* project = ProjectManager::getProject(top);

        auto dataInstance = std::static_pointer_cast<Engine::Instance>(project->getEngine()->getDataModel());

        QObject::connect(switcher, &QComboBox::currentTextChanged, switcher, [=](QString text) {
            int prevIdx = switcher->property("previousIndex").toInt();

            if (text == "New scene") {
                switcher->setCurrentIndex(prevIdx);

                const int newIndex = switcher->count() - 2;

                QDialog dialog(switcher->window());
                dialog.setWindowTitle("Create Scene");
                dialog.setMinimumSize(480, 250);
                dialog.setModal(true);

                QVBoxLayout* mainLayout = new QVBoxLayout(&dialog);
                mainLayout->setContentsMargins(20, 20, 20, 20);
                mainLayout->setSpacing(25);

                QFormLayout* formLayout = new QFormLayout();
                formLayout->setLabelAlignment(Qt::AlignLeft);
                formLayout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);

                QLineEdit* nameEdit = new QLineEdit("Scene " + QString::number(newIndex + 1));
                nameEdit->setMaxLength(15);
                formLayout->addRow("Scene Name", nameEdit);

                QLabel* sceneNameError = new QLabel("");
                sceneNameError->setStyleSheet("color: red;");
                sceneNameError->hide();

                formLayout->addWidget(sceneNameError);

                mainLayout->addLayout(formLayout);
                mainLayout->addStretch();

                auto* buttonBox = new QDialogButtonBox(&dialog);

                QPushButton* cancelButton = buttonBox->addButton("Cancel", QDialogButtonBox::NoRole);
                QPushButton* saveButton = buttonBox->addButton("Save", QDialogButtonBox::NoRole);

                QObject::connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
                QObject::connect(saveButton, &QPushButton::clicked, &dialog, &QDialog::accept);

                if (QPushButton* saveButton = buttonBox->button(QDialogButtonBox::Save)) {
                    saveButton->setText("Create Scene");
                }

                mainLayout->addWidget(buttonBox);

                nameEdit->setFocus();

                if (dialog.exec() != QDialog::Accepted || !validateSceneCreation(nameEdit->text())) {
                    QSignalBlocker blocker(switcher);
                    return;
                }

                switcher->insertItem(newIndex, nameEdit->text());
                switcher->setCurrentIndex(newIndex);
            } else {
                prevIdx = switcher->currentIndex();
                switcher->setProperty("previousIndex", prevIdx);
                const QByteArray utf8 = text.toUtf8();
                const std::string sceneName(utf8.constData(), static_cast<size_t>(utf8.size()));
                Engine::PlaceDeserializer::loadScene(sceneName, project->projectPath, dataInstance);
            }
            });
	}
}