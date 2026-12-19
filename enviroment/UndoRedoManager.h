#pragma once
#include "ActionStack.h"
#include "PhotoList.h"

class UndoRedoManager {
private:
    ActionStack undoStack;
    ActionStack redoStack;
    PhotoList& photos;
public:
    UndoRedoManager(PhotoList& list);
    void pushUndo(const Action& action);
    void undoLastAction();
    void redoLastAction();
};
