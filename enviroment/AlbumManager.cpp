#include "AlbumManager.h"
#include <iostream>
using namespace std;

template<typename T>
AlbumPhotoNode<T>::AlbumPhotoNode() {
        next = nullptr;
    }

template<typename T>
AlbumPhotoNode<T>::AlbumPhotoNode(T element) {
        this->id = element;
        next = nullptr;
    }

template<typename T>
AlbumManager<T>::AlbumManager(const string& n)
        : name(n), head(nullptr), tail(nullptr), size(0) {
    }

template<typename T>
AlbumManager<T>::AlbumManager()
        : name(""), head(nullptr), tail(nullptr), size(0) {
    }

template<typename T>
void AlbumManager<T>::insertPhoto(T new_data) {
        AlbumPhotoNode<T>* newNode = new AlbumPhotoNode<T>(new_data);

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->next = head;
            head = newNode;
        }

        size++;
    }

template<typename T>
void AlbumManager<T>::renameAlbum(const string& newName) {
        name = newName;
    }

template<typename T>
void AlbumManager<T>::clearAlbum() {
        while (head != nullptr) {
            AlbumPhotoNode<T>* tmp = head;
            head = head->next;
            delete tmp;
        }

        tail = nullptr;
        size = 0;
    }

template<typename T>
void AlbumManager<T>::displayAlbum() {
        AlbumPhotoNode<T>* current = head;

        if (current == nullptr) {
            cout << "No photos" << endl;
            return;
        }

        while (current != nullptr) {
            cout << current->id << " -> ";
            current = current->next;
        }

        cout << "NULL";
    }

template<typename T>
void AlbumManager<T>::removeAlbumPhoto(T nodeid) {

        if (head == nullptr) {
            cout << "Album is empty!\n";
            return;
        }

        // Case 1: Remove head
        if (head->id == nodeid) {
            AlbumPhotoNode<T>* temp = head;

            head = head->next;

            // If the list becomes empty
            if (head == nullptr) {
                tail = nullptr;
            }

            delete temp;
            size--;

            cout << "Photo deleted successfully!\n";
            return;
        }

        // Case 2: Search for the node
        AlbumPhotoNode<T>* current = head;

        while (current->next != nullptr &&
               current->next->id != nodeid) {
            current = current->next;
        }

        // Case 3: ID not found
        if (current->next == nullptr) {
            cout << "ID not found!\n";
            return;
        }

        // Case 4: Remove middle or last node
        AlbumPhotoNode<T>* temp = current->next;

        current->next = temp->next;

        // Update tail if deleting the last node
        if (temp == tail) {
            tail = current;
        }

        delete temp;
        size--;

        cout << "Photo deleted successfully!\n";
    }

template<typename T>
int AlbumManager<T>::getSize() {
        return size;
    }

template<typename T>
AlbumManager<T>::~AlbumManager() {
        clearAlbum();
    }

template class AlbumManager<int>;
