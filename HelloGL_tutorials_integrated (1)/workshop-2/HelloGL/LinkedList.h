#pragma once

#include "SceneObject.h"

struct ListNode
{
    SceneObject* data;
    ListNode* next;
};

class LinkedList
{
private:
    ListNode* _head;

public:
    LinkedList();
    ~LinkedList();

    void InsertFirst(SceneObject* object);
    void DrawAll();
    void UpdateAll();
    void DeleteList();
};
