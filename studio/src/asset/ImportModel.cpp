#include <asset/ImportModel.h>
#include <core/Reflection.h>
#include <ui/docks/Explorer.h>
#include <core/InstanceHandler.h>
#include <ui/window/MainWindow.h>
#include <datamodel/DataModel.h>
#include <engine/services/world/World.h>
#include <project/Project.h>
#include <QWidget>
#include <QDialog>
#include <QFileInfo>
#include <QVBoxLayout>
#include <QByteArray>
#include <QObject>
#include <QPushButton>

namespace Editor {
	void importModel(QWidget* window, QFileInfo fileInfo) {
        QDialog dialog(window);
        dialog.setWindowTitle("Import model");
        dialog.setFixedSize(600, 750);
        dialog.setWindowFlags(Qt::Dialog | Qt::CustomizeWindowHint | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
        dialog.setModal(true);

        auto* mainLayout = new QVBoxLayout(&dialog);
        mainLayout->setContentsMargins(16, 12, 16, 12);
        mainLayout->setSpacing(10);

        mainLayout->addStretch();

        auto* buttonLayout = new QHBoxLayout();
        buttonLayout->addStretch();

        auto* closeButton = new QPushButton("Close", &dialog);
        closeButton->setStyleSheet(
            "QPushButton { background-color: #2f3039; color: #ffffff; border: none;"
            "padding: 6px 16px; border-radius: 4px; }"
            "QPushButton:hover { background-color: #3a3b46; }"
        );

        auto* importButton = new QPushButton("Import", &dialog);
        importButton->setStyleSheet(
            "QPushButton { background-color: #2f3039; color: #ffffff; border: none;"
            "padding: 6px 16px; border-radius: 4px; }"
            "QPushButton:hover { background-color: #3a3b46; }"
        );

        QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
        QObject::connect(importButton, &QPushButton::clicked, &dialog, [&dialog, fileInfo, window]() {
            dialog.accept();

            Project* project = ProjectManager::getProject(window);
            if (!project) return;

            Engine::EngineInstance* engine = project->getEngine();
            if (!engine) return;

            Engine::ServiceProvider* serviceProvider = engine->getProvider();
            if (Engine::World* world = serviceProvider->getService<Engine::World>()) {
                QByteArray utf8 = fileInfo.baseName().toUtf8();
                std::string modelName(utf8.constData(), utf8.size());

                auto* treeWidget = window->findChild<QTreeWidget*>("EditorExplorerTreeWidget");
                QTreeWidgetItem* worldItem = Engine::GetEngineInstance(treeWidget, world);
                MainWindow* mainWindow = dynamic_cast<MainWindow*>(window->window());
                Engine::InsertInstanceSet instanceInserted = Engine::insertInstance("Model", worldItem, mainWindow);
                instanceInserted.instance->setName(modelName);
                treeWidget->setCurrentItem(instanceInserted.item);
            }
            });

        buttonLayout->addWidget(closeButton);
        buttonLayout->addWidget(importButton);
        mainLayout->addLayout(buttonLayout);

        dialog.exec();
	}
}