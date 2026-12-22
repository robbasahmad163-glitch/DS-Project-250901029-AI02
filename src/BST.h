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

    ~BST()
    {
        clear(root);
    }
};

#endif