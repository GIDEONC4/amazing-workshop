#include "LinkedList.h"

LinkedList::LinkedList()
{
    _head = nullptr;
}

LinkedList::~LinkedList()
{
    DeleteList();
}

void LinkedList::InsertFirst(SceneObject* object)
{
    ListNode* newNode = new ListNode();
    newNode->data = object;
    newNode->next = _head;
    _head = newNode;
}

void LinkedList::DrawAll()
{
    ListNode* current = _head;

    while (current != nullptr)
    {
        if (current->data != nullptr)
        {
            current->data->Draw();
        }

        current = current->next;
    }
}

void LinkedList::UpdateAll()
{
    ListNode* current = _head;

    while (current != nullptr)
    {
        if (current->data != nullptr)
        {
            current->data->Update();
        }

        current = current->next;
    }
}

void LinkedList::DeleteList()
{
    ListNode* current = _head;

    while (current != nullptr)
    {
        ListNode* temp = current;
        current = current->next;
        delete temp->data;
        delete temp;
    }

    _head = nullptr;
}
