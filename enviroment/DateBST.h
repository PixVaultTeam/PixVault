#pragma once
#include "Photo.h"
#include <string>
using namespace std;

// Separate node: BST links store Photo pointers, unlike DLL PhotoNode.
struct BSTPhotoLink {
    Photo* photo;
    BSTPhotoLink* next;
};
struct BSTNode {
    string date;
    BSTPhotoLink* photos;
    BSTNode* left;
    BSTNode* right;
};

class DateBST {
private:
    BSTNode* root;
    BSTNode* insert(BSTNode* node, Photo* p);
    BSTNode* findMin(BSTNode* node);
    BSTNode* removeNode(BSTNode* node, const string& date);
    BSTNode* find(const string& date) const;
    void printList(BSTPhotoLink* list) const;
    void inOrder(BSTNode* node) const;
    void rangeHelper(BSTNode* node, const string& from, const string& to, bool& found) const;
    void clear(BSTNode* node);
public:
    DateBST();
    ~DateBST();
    DateBST(const DateBST&) = delete;
    DateBST& operator=(const DateBST&) = delete;
    void insertIntoBST(Photo* p);
    bool deleteFromBST(const string& date, int id);
    bool searchByDate(const string& date) const;
    bool searchByRange(const string& from, const string& to) const;
    void displaySortedByDate() const;
};
