#ifndef AVL_H
#define AVL_H

#include "Vehicle.h"

class AVL
{
private:
    struct Node
    {
        Vehicle data;
        Node* left;
        Node* right;
        int height;
    };

    Node* root = nullptr;

    int height(Node* node) const
    {
        if (node == nullptr)
            return 0;

        return node->height;
    }

    void updateHeight(Node* node)
    {
        int left = height(node->left);
        int right = height(node->right);

        if (left > right)
            node->height = left + 1;
        else
            node->height = right + 1;
    }

    int balance(Node* node) const
    {
        return height(node->left) - height(node->right);
    }

    Node* rotateRight(Node* node)
    {
        Node* top = node->left;
        node->left = top->right;
        top->right = node;

        updateHeight(node);
        updateHeight(top);
        return top;
    }

    Node* rotateLeft(Node* node)
    {
        Node* top = node->right;
        node->right = top->left;
        top->left = node;

        updateHeight(node);
        updateHeight(top);
        return top;
    }

    Node* rebalance(Node* node)
    {
        updateHeight(node);
        int b = balance(node);

        if (b > 1)
        {
            if (balance(node->left) < 0)
                node->left = rotateLeft(node->left);

            return rotateRight(node);
        }

        if (b < -1)
        {
            if (balance(node->right) > 0)
                node->right = rotateRight(node->right);

            return rotateLeft(node);
        }

        return node;
    }

    Node* insertNode(Node* node, const Vehicle& v, bool& added)
    {
        if (node == nullptr)
        {
            added = true;
            return new Node{v, nullptr, nullptr, 1};
        }

        if (v.registrationID < node->data.registrationID)
            node->left = insertNode(node->left, v, added);
        else if (v.registrationID > node->data.registrationID)
            node->right = insertNode(node->right, v, added);
        else
            return node; // Duplicate ID

        return rebalance(node);
    }

    int checkHeight(Node* node) const
    {
        if (node == nullptr)
            return 0;

        int left = checkHeight(node->left);
        int right = checkHeight(node->right);

        if (left < 0 || right < 0 || left - right > 1 || right - left > 1)
            return -1;

        int expected = left + 1;
        if (right > left)
            expected = right + 1;

        if (node->height != expected)
            return -1;

        return expected;
    }

    void clear(Node* node)
    {
        if (node == nullptr)
            return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    AVL() = default;
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    bool insert(const Vehicle& v)
    {
        bool added = false;
        root = insertNode(root, v, added);
        return added;
    }

    Vehicle* search(int id)
    {
        Node* temp = root;

        while (temp != nullptr)
        {
            if (id == temp->data.registrationID)
                return &temp->data;

            if (id < temp->data.registrationID)
                temp = temp->left;
            else
                temp = temp->right;
        }

        return nullptr;
    }

    void loadUnique(const Vehicle vehicles[], int size)
    {
        clear(root);
        root = nullptr;

        for (int i = 0; i < size; i++)
            insert(vehicles[i]);
    }

    int getHeight() const
    {
        return height(root);
    }

    bool isBalanced() const
    {
        return checkHeight(root) >= 0;
    }

    ~AVL()
    {
        clear(root);
    }
};

#endif
