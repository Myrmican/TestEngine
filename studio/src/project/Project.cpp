#include <string>
#include <QString>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDialog>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QFormLayout>
#include <QComboBox>
#include <QTextEdit>
#include <QLineEdit>
#include <QCheckBox>
#include <QStackedWidget>
#include <QPushButton>
#include <QButtonGroup>
#include <QTimer>
#include <QMessageBox>
#include <QApplication>
#include <editor/EditorWindow.h>
#include <project/Project.h>
#include <ui/ProjectLoadingDialog.h>
#include <engine/serialization/PlaceDeserializer.h>
#include <ui/window/MainWindow.h>
#include <boost/algorithm/string.hpp>
#include <memory>
#include <iostream>

Project::Project(const QFileInfo fileInfo, const QString projectName) {
    name = projectName.isEmpty() ? fileInfo.baseName() : projectName;

    try {
        engine = std::make_unique<Engine::EngineInstance>();
        engine->init();

        scriptEngine = std::make_unique<Engine::ScriptEngine>(engine->getDataModel().get());

        QFile file(fileInfo.absoluteFilePath());
        if (!file.open(QIODevice::ReadOnly)) {
			std::cout << "Failed to open file: " << fileInfo.absoluteFilePath().toStdString() << std::endl;
            return;
        }

        QFile templateFile(QDir(QCoreApplication::applicationDirPath()).filePath("content/Place1.tep"));
        if (!templateFile.open(QIODevice::ReadOnly)) {
            std::cout << "Failed to open default template" << std::endl;
            return;
        }

        this->projectPath = fileInfo.absoluteFilePath().toStdString();

        const QByteArray rawData = file.readAll();
        const QByteArray templateRawData = templateFile.readAll();

        if (fileInfo.suffix() == "rbxlx") {
            Engine::PlaceDeserializer::loadFromRoblox(
                std::string_view(rawData.constData(), static_cast<size_t>(rawData.size())),
                std::string_view(templateRawData.constData(), static_cast<size_t>(templateRawData.size())),
                engine->getDataModel().get()
            );
            return;
        }

		Engine::PlaceDeserializer::loadFromFile(std::string_view(rawData.constData(), static_cast<size_t>(rawData.size())), engine.get());
    } catch (const std::exception& e) {
        qCritical() << "Failed to initialize EngineInstance:" << e.what();
    }
}

void Project::setEditorWindow(std::unique_ptr<Engine::EditorWindow> window) {
    editorWindow = std::move(window);
}

Project::~Project() = default;

namespace ProjectManager {
    Project* ProjectManager::createNew(MainWindow* parent) {
        QDialog dialog(parent);
        dialog.setWindowTitle("Create Project");
        dialog.setMinimumSize(480, 250);
        dialog.setModal(true);

        QVBoxLayout* mainLayout = new QVBoxLayout(&dialog);
        mainLayout->setContentsMargins(20, 20, 20, 20);
        mainLayout->setSpacing(25);

        QFormLayout* formLayout = new QFormLayout();
        formLayout->setLabelAlignment(Qt::AlignLeft);
        formLayout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);

        QLineEdit* nameEdit = new QLineEdit("Untitled Game");
        formLayout->addRow("Project Name", nameEdit);

        QWidget* pathContainer = new QWidget(&dialog);
        QHBoxLayout* pathLayout = new QHBoxLayout(pathContainer);
        pathLayout->setContentsMargins(0, 0, 0, 0);
        pathLayout->setSpacing(0);

        QLineEdit* pathEdit = new QLineEdit(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
        QPushButton* browseButton = new QPushButton("Browse...");

        pathLayout->addWidget(pathEdit);
        pathLayout->addWidget(browseButton);

        QLabel* projectDirectoryError = new QLabel("");
        projectDirectoryError->setStyleSheet("color: red;");
        //projectDirectoryError->hide();
        
        QWidget* pathField = new QWidget(&dialog);
        QVBoxLayout* fieldLayout = new QVBoxLayout(pathField);
        fieldLayout->setContentsMargins(0, 0, 0, 0);
        fieldLayout->setSpacing(2);
        fieldLayout->addWidget(pathContainer);
        fieldLayout->addWidget(projectDirectoryError);

        formLayout->addRow("Project Path", pathField);

        QComboBox* dimensionBox = new QComboBox();
        dimensionBox->addItem("3D");
        dimensionBox->addItem("2D");
        formLayout->addRow("Dimension", dimensionBox);

        QPushButton* importRobloxButton = new QPushButton(&dialog);
        importRobloxButton->setText("Import RBXLX");
        formLayout->addRow(importRobloxButton);

        mainLayout->addLayout(formLayout);
        mainLayout->addStretch();

        QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);

        QString selectedRobloxFile;

        QObject::connect(browseButton, &QPushButton::clicked, &dialog, [pathEdit, &dialog]() {
            QString dir = QFileDialog::getExistingDirectory(&dialog, "Select Project Directory", pathEdit->text());
            if (!dir.isEmpty()) {
                pathEdit->setText(dir);
            }
            });

        QObject::connect(importRobloxButton, &QPushButton::pressed, [&dialog, parent, &selectedRobloxFile]() {
            QString path = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
            QString filePath = QFileDialog::getOpenFileName(parent, "Select Place File", path, "Roblox Place (*.rbxlx)");
            if (!filePath.isEmpty()) {
                selectedRobloxFile = filePath;
                dialog.accept();
            }
            });

        QObject::connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (QPushButton* saveButton = buttonBox->button(QDialogButtonBox::Save)) {
            saveButton->setText("Create");
        }

        mainLayout->addWidget(buttonBox);

        nameEdit->setFocus();

        if (dialog.exec() != QDialog::Accepted) {
            return nullptr;
        }

        QDir targetDir(QString::fromStdString(boost::trim_copy(pathEdit->text().toStdString())));
        if (!targetDir.exists() && !targetDir.mkpath(".")) {
            QMessageBox::critical(&dialog, "Error", "Failed to create project directory.");
            return nullptr;
        }

        QString cleanName = nameEdit->text().trimmed();
        if (cleanName.isEmpty()) {
            cleanName = "Untitled Game";
        }

        QString destFilePath = targetDir.filePath(cleanName + ".tep");
        if (QFile::exists(destFilePath)) {
            QMessageBox::warning(&dialog, "File Exists", "A project file with that name already exists in this folder.");
            return nullptr;
        }

		const QString defaultTemplatePath = QDir(QCoreApplication::applicationDirPath()).filePath("content/Place1.tep");

        QFile srcFile(defaultTemplatePath);
        if (!srcFile.exists()) {
            QMessageBox::critical(&dialog, "Error", "Template not found.");
            return nullptr;
        }
        if (!QFile::copy(defaultTemplatePath, destFilePath)) {
            QFile checkFile(defaultTemplatePath);
            QMessageBox::critical(
                &dialog,
                "Error",
                "Failed to copy template file from:\n" + defaultTemplatePath + "\nto:\n" + destFilePath + "\nReason: " + checkFile.errorString()
            );
            return nullptr;
        }

        if (!selectedRobloxFile.isEmpty()) {
            QFileInfo fileInfo(selectedRobloxFile);
            return new Project(fileInfo);
        }

        QFile::setPermissions(destFilePath, QFile::permissions(destFilePath) | QFileDevice::WriteUser);

        QFileInfo fileInfo(destFilePath);
        Project* newProject = new Project(fileInfo, nameEdit->text().trimmed());
        newProject->is2D = dimensionBox->currentText() == "2D";

        parent->unsavedChanges = true;

        return newProject;
    }

	Project* openFile(MainWindow* parent) {
		QString path = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);

		QString filePath = QFileDialog::getOpenFileName(parent, "Open Project", path, "Engine Files (*.tep);;Roblox Place (*.rbxlx)");
        if (filePath.isEmpty()) return nullptr;

        QFileInfo fileInfo(filePath);
        QString fileName = fileInfo.completeBaseName();

        QFile* projectFile = new QFile(filePath);
		
        Project* newProject = new Project(fileInfo);

        parent->unsavedChanges = true;

        return newProject;
	}

    Project* openProject(QString filePath, QStackedWidget* workspaceStack) {
		QFileInfo fileInfo(filePath);

		MainWindow* window = qobject_cast<MainWindow*>(workspaceStack->parentWidget());

		Project* newProject = new Project(fileInfo);

        auto loadingDialog = new ProjectLoadingDialog(newProject->name, window);
        loadingDialog->setAttribute(Qt::WA_DeleteOnClose);
        loadingDialog->show();

        QTimer::singleShot(0, window, [window, workspaceStack, newProject, loadingDialog]() {
            loadingDialog->setStatus("Building editor...");
            QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);

            newProject->setEditorWindow(
                std::make_unique<Engine::EditorWindow>(newProject, workspaceStack->widget(1), window)
            );

            workspaceStack->setCurrentIndex(1);
            loadingDialog->close();
            });

        window->unsavedChanges = true;

        return newProject;
    }

    Project* getProject(QWidget* contextWidget) {
        QWidget* current = contextWidget;

        while (current) {
            QVariant prop = current->property("projectInstance");
            if (prop.isValid()) {
                return static_cast<Project*>(prop.value<void*>());
            }
            current = current->parentWidget();
        }

        return nullptr;
    }
}