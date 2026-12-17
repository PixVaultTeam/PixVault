#include "DateBST.h"
#include <iostream>
using namespace std;

BSTNode* DateBST::insert(BSTNode* node, Photo* p) {
        if (node == nullptr)
            return new BSTNode{ p->date, new BSTPhotoLink{p, nullptr}, nullptr, nullptr };

        if (p->date < node->date)
            node->left = insert(node->left, p);
        else if (p->date > node->date)
            node->right = insert(node->right, p);
        else {
            BSTPhotoLink** link = &node->photos;
            while (*link != nullptr) {
                if ((*link)->photo->id == p->id)
                    return node;
                link = &(*link)->next;
            }
            *link = new BSTPhotoLink{ p, nullptr };
        }
        return node;
    }

BSTNode* DateBST::findMin(BSTNode* node) {
        while (node->left != nullptr)
            node = node->left;
        return node;
    }

BSTNode* DateBST::removeNode(BSTNode* node, const string& date) {
        if (node == nullptr) return nullptr;

        if (date < node->date) {
            node->left = removeNode(node->left, date);
        }
        else if (date > node->date) {
            node->right = removeNode(node->right, date);
        }
        else if (node->left == nullptr || node->right == nullptr) {
            BSTNode* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }
        else {
            BSTNode* successor = findMin(node->right);
            node->date = successor->date;
            node->photos = successor->photos;
            successor->photos = nullptr;
            node->right = removeNode(node->right, node->date);
        }
        return node;
    }

BSTNode* DateBST::find(const string& date) const {
        BSTNode* current = root;
        while (current != nullptr && current->date != date)
            current = date < current->date ? current->left : current->right;
        return current;
    }

void DateBST::printList(BSTPhotoLink* list) const {
        for (; list != nullptr; list = list->next)
            cout << list->photo->date << "  #" << list->photo->id
            << "  " << list->photo->name << '\n';
    }

void DateBST::inOrder(BSTNode* node) const {
        if (node == nullptr) return;
        inOrder(node->left);
        printList(node->photos);
        inOrder(node->right);
    }

void DateBST::rangeHelper(BSTNode* node, const string& from, const string& to,
        bool& found) const {
        if (node == nullptr) return;

        if (from < node->date)
            rangeHelper(node->left, from, to, found);

        if (node->date >= from && node->date <= to) {
            printList(node->photos);
            found = true;
        }

        if (to > node->date)
            rangeHelper(node->right, from, to, found);
    }

void DateBST::clear(BSTNode* node) {
        if (node == nullptr) return;
        clear(node->left);
        clear(node->right);
        while (node->photos != nullptr) {
            BSTPhotoLink* temp = node->photos;
            node->photos = temp->next;
            delete temp;
        }
        delete node;
    }

DateBST::DateBST() : root(nullptr) {}

DateBST::~DateBST() { clear(root); }

void DateBST::insertIntoBST(Photo* p) {
        if (p != nullptr) root = insert(root, p);
    }

bool DateBST::deleteFromBST(const string& date, int id) {
        BSTNode* node = find(date);
        if (node == nullptr) return false;

        BSTPhotoLink** link = &node->photos;
        while (*link != nullptr && (*link)->photo->id != id)
            link = &(*link)->next;
        if (*link == nullptr) return false;

        BSTPhotoLink* temp = *link;
        *link = temp->next;
        delete temp;

        if (node->photos == nullptr)
            root = removeNode(root, date);
        return true;
    }

bool DateBST::searchByDate(const string& date) const {
        BSTNode* node = find(date);
        if (node == nullptr) return false;
        printList(node->photos);
        return true;
    }

bool DateBST::searchByRange(const string& from, const string& to) const {
        bool found = false;
        rangeHelper(root, from, to, found);
        return found;
    }

void DateBST::displaySortedByDate() const { inOrder(root); }
