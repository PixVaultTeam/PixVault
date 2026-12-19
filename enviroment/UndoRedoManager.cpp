#include "UndoRedoManager.h"
#include <iostream>
using namespace std;

UndoRedoManager::UndoRedoManager(PhotoList& list, DateBST& dateIndex)
    : photos(list), bst(dateIndex) {}

void UndoRedoManager::pushUndo(const Action& action) {
    undoStack.push(action);
    redoStack.clear();
}

// Integration: keep the date index synchronized with the linked list.
bool UndoRedoManager::apply(const Action& a, bool reverse) {
    if (a.type == ADD || a.type == DELETE) {
        bool insert = (a.type == ADD) != reverse;
        const Photo& p = (a.type == ADD) ? a.after : a.before;
        if (insert) {
            if (!photos.addPhoto(a.index, p)) return false;
            bst.insertIntoBST(&photos.searchByID(p.id)->data);
            return true;
        }
        PhotoNode* node = photos.searchByID(p.id);
        if (!node) return false;
        if (!bst.deleteFromBST(node->data.date, p.id)) return false;
        return photos.deletePhoto(p.id);
    }
    const Photo& target = reverse ? a.before : a.after;
    PhotoNode* node = photos.searchByID(a.before.id);
    if (!node) return false;
    Photo old = node->data;
    if (!bst.deleteFromBST(old.date, old.id)) return false;
    if (!photos.updatePhoto(old.id, target)) {
        bst.insertIntoBST(&node->data);
        return false;
    }
    bst.insertIntoBST(&node->data);
    return true;
}

void UndoRedoManager::undoLastAction() {
    if (undoStack.isEmpty()) { cout << "Nothing to undo!\n"; return; }
    Action a = undoStack.pop();
    if (apply(a, true)) { redoStack.push(a); cout << "Undo completed!\n"; }
    else { undoStack.push(a); cout << "Undo failed!\n"; }
}

void UndoRedoManager::redoLastAction() {
    if (redoStack.isEmpty()) { cout << "Nothing to redo!\n"; return; }
    Action a = redoStack.pop();
    if (apply(a, false)) { undoStack.push(a); cout << "Redo completed!\n"; }
    else { redoStack.push(a); cout << "Redo failed!\n"; }
}
