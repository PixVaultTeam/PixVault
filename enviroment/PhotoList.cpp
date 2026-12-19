#include "PhotoList.h"
#include <iostream>
using namespace std;

PhotoList::PhotoList()
        : head(nullptr), tail(nullptr),
          current(nullptr), size(0) {}

bool PhotoList::addPhoto(int index, const Photo& p) {
        if (index < 0 || index > size) {
            cout << "Invalid Index!" << endl;
            return false;
        }

        if (searchByID(p.id) != nullptr) {
            cout << "Photo with this ID already exists!" << endl;
            return false;
        }

        PhotoNode* newNode = new PhotoNode(p);

        if (head == nullptr) {  // empty
            head = tail = newNode;
            current = newNode;
        }
        else if (index == 0) {  // first LL
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        else if (index == size) {  // last LL
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        else {  // middle
            PhotoNode* current = head;

            for (int i = 0; i < index - 1; i++)
                current = current->next;

            newNode->next = current->next;
            newNode->prev = current;
            current->next->prev = newNode;
            current->next = newNode;
        }

        size++;
        return true;
    }

PhotoNode* PhotoList::searchByID(int id) {
        PhotoNode* current = head;

        while (current != nullptr) {
            if (current->data.id == id)
                return current;

            current = current->next;
        }

        return nullptr;
    }

bool PhotoList::deletePhoto(int id) {
        PhotoNode* target = searchByID(id);

        if (target == nullptr) {
            cout << "Photo not found!" << endl;
            return false;
        }

        if (target == head && target == tail) {  // عنصر واحد
            head = tail = nullptr;
        }
        else if (target == head) {  // first
            head = head->next;
            head->prev = nullptr;
        }
        else if (target == tail) {  // last
            tail = tail->prev;
            tail->next = nullptr;
        }
        else {  // middle
            target->prev->next = target->next;
            target->next->prev = target->prev;
        }

        // عشان current متشاورش على memory اتمسحت
        if (target == current) {
            if (target->next != nullptr)
                current = target->next;
            else
                current = target->prev;
        }

        delete target;
        size--;
        return true;
    }

bool PhotoList::updatePhoto(int id, const Photo& newData) {
        PhotoNode* target = searchByID(id);

        if (target == nullptr) {
            cout << "Photo not found!" << endl;
            return false;
        }

        target->data.name = newData.name;
        target->data.path = newData.path;
        target->data.date = newData.date;
        target->data.size = newData.size;
        target->data.tags = newData.tags;
        return true;
    }

void PhotoList::printPhoto(const Photo& p) {
        cout << "ID: " << p.id << endl;
        cout << "Name: " << p.name << endl;
        cout << "Path: " << p.path << endl;
        cout << "Date: " << p.date << endl;
        cout << "Size: " << p.size << " MB" << endl;
        cout << "Tags: " << p.tags << endl;
        cout << "-----------------------" << endl;
    }

void PhotoList::displayAllPhotos() {
        if (head == nullptr) {
            cout << "No photos to display." << endl;
            return false;
        }

        PhotoNode* temp = head;

        while (temp != nullptr) {
            printPhoto(temp->data);
            temp = temp->next;
        }
    }

void PhotoList::nextPhoto() {
        if (head == nullptr) {
            cout << "No photos to display." << endl;
            return false;
        }

        if (current == nullptr)  // first use
            current = head;
        else if (current->next != nullptr)
            current = current->next;
        else {
            cout << "This is the last photo." << endl;
        }

        printPhoto(current->data);
    }

void PhotoList::previousPhoto() {
        if (head == nullptr) {
            cout << "No photos to display." << endl;
            return false;
        }

        if (current == nullptr)  // first use
            current = tail;
        else if (current->prev != nullptr)
            current = current->prev;
        else {
            cout << "This is the first photo." << endl;
        }

        printPhoto(current->data);
    }

// Added by Integration: helper methods for PhotoManager.
int PhotoList::getSize() const { return size; }

int PhotoList::getPhotoIndex(int id) {
    PhotoNode* node = head;
    int index = 0;
    while (node != nullptr) {
        if (node->data.id == id) return index;
        node = node->next;
        ++index;
    }
    return -1;
}

double PhotoList::getTotalStorage() const {
    double total = 0;
    for (PhotoNode* node = head; node != nullptr; node = node->next)
        total += node->data.size;
    return total;
}

PhotoList::~PhotoList() {
    PhotoNode* node = head;
    while (node != nullptr) {
        PhotoNode* next = node->next;
        delete node;
        node = next;
    }
}
