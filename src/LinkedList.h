#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include "Vehicle.h"

using namespace std;

class LinkedList
{
private:

    struct Node
    {
        Vehicle data;
        Node* next;
    };

    Node* head = nullptr;

    void addFirst(const Vehicle& v)
    {
        Node* newNode = new Node;

        newNode->data = v;
        newNode->next = head;
        head = newNode;
    }

public:

    LinkedList() = default;

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void loadUnique(const Vehicle vehicles[], int size)
    {
        clear();

        for (int i = 0; i < size; i++)
        {
            addFirst(vehicles[i]);
        }
    }

    Vehicle* search(int id)
    {
        Node* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.registrationID == id)
            {
                return &temp->data;
            }

            temp = temp->next;
        }

        return nullptr;
    }

    bool insert(const Vehicle& v)
    {
        if (search(v.registrationID) != nullptr)
        {
            return false;
        }

        addFirst(v);
        return true;
    }

    bool update(const Vehicle& v)
    {
        Vehicle* found = search(v.registrationID);

        if (found == nullptr)
        {
            return false;
        }

        *found = v;
        return true;
    }

    bool remove(int id)
    {
        Node* temp = head;
        Node* previous = nullptr;

        while (temp != nullptr)
        {
            if (temp->data.registrationID == id)
            {
                if (previous == nullptr)
                {
                    head = temp->next;
                }
                else
                {
                    previous->next = temp->next;
                }

                delete temp;
                return true;
            }

            previous = temp;
            temp = temp->next;
        }

        return false;
    }

    int rangeSearch(int low, int high, bool show = false)
    {
        Node* temp = head;
        int count = 0;

        while (temp != nullptr)
        {
            int id = temp->data.registrationID;

            if (id >= low && id <= high)
            {
                count++;

                if (show)
                {
                    cout << id << " "
                         << temp->data.ownerName << " "
                         << temp->data.vehicleName << " "
                         << temp->data.modelYear << endl;
                }
            }

            temp = temp->next;
        }

        return count;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    ~LinkedList()
    {
        clear();
    }
};

#endif