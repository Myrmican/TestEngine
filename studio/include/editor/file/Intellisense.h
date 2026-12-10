#pragma once

#include <QString>
#include <QStringList>
#include <QRegularExpression>

namespace Engine {

    class CodeEditor;

    class Intellisense {
        inline static const QRegularExpression paramRegex = QRegularExpression(R"(\(.*\)\s*$)");
    public:
        Intellisense(CodeEditor* editor);

    private:
        QStringList intellisenseEntries;
    };
}