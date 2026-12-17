#pragma once
#include <string>
using namespace std;

template<typename T>
class AlbumPhotoNode {
public:
    T id;
    AlbumPhotoNode<T>* next;
    AlbumPhotoNode();
    AlbumPhotoNode(T element);
};

template<typename T>
class AlbumManager {
private:
    string name;
    AlbumPhotoNode<T>* head;
    AlbumPhotoNode<T>* tail;
    int size;
public:
    AlbumManager(const string& n);
    AlbumManager();
    void insertPhoto(T new_data);
    void renameAlbum(const string& newName);
    void clearAlbum();
    void displayAlbum();
    void removeAlbumPhoto(T nodeid);
    int getSize();
    ~AlbumManager();
};
