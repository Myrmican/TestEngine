#pragma once

#include <editor/file/Intellisense.h>
#include <QKeyEvent>

namespace Engine {
    class CodeEditor {

    public:
        //QsciLexer* lexer = nullptr;
        Engine::Intellisense* intellisense = nullptr;

        explicit CodeEditor(QWidget* parent = nullptr);
    };
}