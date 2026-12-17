#pragma once
#include "PhotoNode.h"

class PhotoList {
private:
    PhotoNode* head;
    PhotoNode* tail;
    PhotoNode* current;
    int size;

public:
    PhotoList();
    PhotoNode* searchByID(int id);
    //Updated From Void -> Bool For Undo,Redo Funciton
    bool addPhoto(int index, const Photo& p);
    bool deletePhoto(int id);
    bool updatePhoto(int id, const Photo& newData);
    //
    void printPhoto(const Photo& p);
    void displayAllPhotos();
    void nextPhoto();
    void previousPhoto();

    //Addition
    int getSize() const;
    int getPhotoIndex(int id);
    double getTotalStorage() const;
};
