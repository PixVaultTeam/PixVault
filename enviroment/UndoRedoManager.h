#pragma once
#include "ActionStack.h"
#include "PhotoList.h"
#include "DateBST.h"

class UndoRedoManager {
private:
    ActionStack undoStack;
    ActionStack redoStack;
    PhotoList& photos;
    DateBST& bst;
    bool apply(const Action& action, bool reverse);
public:
    UndoRedoManager(PhotoList& list, DateBST& dateIndex);
    void pushUndo(const Action& action);
    void undoLastAction();
    void redoLastAction();
};
