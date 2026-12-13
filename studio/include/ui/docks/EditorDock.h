#pragma once

#include <QDockWidget>
#include <QString>

class EditorDock : public QDockWidget {
	Q_OBJECT

public:
	EditorDock(QString name, QWidget* parent = nullptr);
};