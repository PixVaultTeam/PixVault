#include "ActionStack.h"
#include <iostream>
using namespace std;

ActionStack::ActionStack() { top = nullptr; }
bool ActionStack::isEmpty() { return top == nullptr; }
void ActionStack::push(const Action& a) {
    ActionNode* newNode = new ActionNode(a);
    newNode->next = top;
    top = newNode;
}
Action ActionStack::pop() {
    if (isEmpty()) {
        cout << "Stack is empty!" << endl;
        return Action();
    }
    ActionNode* temp = top;
    Action a = top->data;
    top = top->next;
    delete temp;
    return a;
}
void ActionStack::clear() {
    while (!isEmpty()) pop();
}
ActionStack::~ActionStack() { clear(); }
