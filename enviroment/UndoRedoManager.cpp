#include "UndoRedoManager.h"
#include <iostream>
using namespace std;

UndoRedoManager::UndoRedoManager(PhotoList& list) : photos(list) {}

void UndoRedoManager::pushUndo(const Action& action) {
    undoStack.push(action);
    redoStack.clear(); //we remove bec it's the last push action
}

void UndoRedoManager::undoLastAction() {
    if (undoStack.isEmpty()) {
        cout << "Nothing to undo!" << endl;
        return;
    }
    Action action = undoStack.pop();
    if (action.type == ADD) {
        photos.deletePhoto(action.after.id);
    } else if (action.type == DELETE) {
        photos.addPhoto(action.index, action.before);
    } else if (action.type == UPDATE) {
        photos.updatePhoto(action.before.id, action.before);
    }
    redoStack.push(action);
    cout << "Undo completed!" << endl;
}

void UndoRedoManager::redoLastAction() {
    if (redoStack.isEmpty()) {
        cout << "Nothing to redo!" << endl;
        return;
    }
    Action action = redoStack.pop();
    if (action.type == ADD) {
        photos.addPhoto(action.index, action.after);
    } else if (action.type == DELETE) {
        photos.deletePhoto(action.before.id);
    } else if (action.type == UPDATE) {
        photos.updatePhoto(action.after.id, action.after);
    }
    undoStack.push(action);
    cout << "Redo completed!" << endl;
}
