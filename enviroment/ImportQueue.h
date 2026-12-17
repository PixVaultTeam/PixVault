#pragma once
#include "Photo.h"
#include <iostream>
#include <string>
using namespace std;

template <typename T>
class QueueNode {
public:
    T element;
    QueueNode<T>* next;

    QueueNode() {
        next = nullptr;
    }

    QueueNode(T element) {
        this->element = element;
        next = nullptr;
    }
};
struct ImportRequest {
    string name;
    string path;

    ImportRequest(string n = "", string p = "") {
        name = n;
        path = p;
    }
};
template <typename T>
class Queue {
private:
    QueueNode<T>* front;
    QueueNode<T>* rear;
    int size;

public:
    Queue() {
        front = rear = nullptr;
        size = 0;
    }

    void enqueue(T new_data) {
        QueueNode<T>* newNode = new QueueNode<T>(new_data);

        if (front == nullptr) {
            front = newNode;
            rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    T dequeue() {

        if (isEmpty()) {
            cout << "Queue is empty!"<<endl;
            return T();
        }
        QueueNode<T>* temp = front;
        T element = temp->element;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        size--;

        return element;
    }

    bool isEmpty() const{
        return front == nullptr;
    }

    int getSize() const {
        return size;
    }

void Clear() {
    while (!isEmpty()) {
        dequeue();
    }
}

~Queue() {
    while (front != nullptr) {
        QueueNode<T>* delptr = front;
        front = front->next;
        delete delptr;
    }

    rear = nullptr;
    size = 0;
}
};


extern Queue<ImportRequest> importQueue;
extern Queue<int> usedPhotoIDs;

void importMultiPhotos();
void displayPendingImports();
void processImportQueue();
void bulkImportMenu();
