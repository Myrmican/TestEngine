#pragma once

#include <QObject>
#include <QEvent>
#include <QTextEdit>
#include <ui/window/MainWindow.h>
#include <ui/docks/EditorDock.h>
#include <project/Project.h>

class Output : public EditorDock {
    Q_OBJECT

public:
    QTextEdit* textEdit;

    Output(MainWindow* window, Project* project);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
};