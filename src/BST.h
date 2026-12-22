#ifndef BST_H
#define BST_H

#include <iostream>
#include "Vehicle.h"

using namespace std;

class BST
{
private:

    struct Node
    {
        Vehicle data;
        Node* left;
        Node* right;
    };

    Node* root;

    Node* createNode(const Vehicle& v)
    {
        Node* newNode = new Node;

        newNode->data = v;
        newNode->left = nullptr;
        newNode->right = nullptr;

        return newNode;
    }

    void clear(Node* temp)
    {
        if (temp == nullptr)
        {
            return;
        }

        clear(temp->left);
        clear(temp->right);

        delete temp;
    }

    Node* deleteNode(Node* temp, int id)
    {
        if (temp == nullptr)
        {
            return nullptr;
        }

        if (id < temp->data.registrationID)
        {
            temp->left = deleteNode(temp->left, id);
        }

        else if (id > temp->data.registrationID)
        {
            temp->right = deleteNode(temp->right, id);
        }

        else
        {
            if (temp->left == nullptr)
            {
                Node* child = temp->right;
                delete temp;
                return child;
            }

            if (temp->right == nullptr)
            {
                Node* child = temp->left;
                delete temp;
                return child;
            }

            Node* successor = temp->right;

            while (successor->left != nullptr)
            {
                successor = successor->left;
            }

            temp->data = successor->data;

            temp->right = deleteNode(
                temp->right,
                successor->data.registrationID
            );
        }

        return temp;
    }

    int findRange(Node* temp, int low, int high, bool show)
    {
        if (temp == nullptr)
        {
            return 0;
        }

        int count = 0;
        int id = temp->data.registrationID;

        if (id > low)
        {
            count += findRange(temp->left, low, high, show);
        }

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

        if (id < high)
        {
            count += findRange(temp->right, low, high, show);
        }

        return count;
    }

public:

    BST()
    {
        root = nullptr;
    }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(const Vehicle& v)
    {
        if (root == nullptr)
        {
            root = createNode(v);
            return true;
        }

        Node* temp = root;

        while (temp != nullptr)
        {
            if (v.registrationID < temp->data.registrationID)
            {
                if (temp->left == nullptr)
                {
                    temp->left = createNode(v);
                    return true;
                }

                temp = temp->left;
            }

            else if (v.registrationID > temp->data.registrationID)
            {
                if (temp->right == nullptr)
                {
                    temp->right = createNode(v);
                    return true;
                }

                temp = temp->right;
            }

            else
            {
                return false;
            }
        }

        return false;
    }

    Vehicle* search(int id)
    {
        Node* temp = root;

        while (temp != nullptr)
        {
            if (id == temp->data.registrationID)
            {
                return &temp->data;
            }

            else if (id < temp->data.registrationID)
            {
                temp = temp->left;
            }

            else
            {
                temp = temp->right;
            }
        }

        return nullptr;
    }

    void loadUnique(const Vehicle vehicles[], int size)
    {
        clear(root);
        root = nullptr;

        for (int i = 0; i < size; i++)
        {
            insert(vehicles[i]);
        }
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
        if (search(id) == nullptr)
        {
            return false;
        }

        root = deleteNode(root, id);

        return true;
    }

    int rangeSearch(int low, int high, bool show = false)
    {
        return findRange(root, low, high, show);
    }

    ~BST()
    {
        clear(root);
    }
};

#endif