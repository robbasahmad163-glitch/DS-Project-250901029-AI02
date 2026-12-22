#ifndef AVL_H
#define AVL_H

#include <iostream>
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
            return node;

        return rebalance(node);
    }

    Node* deleteNode(Node* node, int id, bool& removed)
    {
        if (node == nullptr)
            return nullptr;

        if (id < node->data.registrationID)
            node->left = deleteNode(node->left, id, removed);
        else if (id > node->data.registrationID)
            node->right = deleteNode(node->right, id, removed);
        else
        {
            removed = true;

            if (node->left == nullptr || node->right == nullptr)
            {
                Node* child = node->left;
                if (child == nullptr)
                    child = node->right;

                delete node;
                return child;
            }

            Node* successor = node->right;
            while (successor->left != nullptr)
                successor = successor->left;

            node->data = successor->data;
            node->right = deleteNode(node->right, node->data.registrationID, removed);
        }

        return rebalance(node);
    }

    int findRange(Node* node, int low, int high, bool show) const
    {
        if (node == nullptr)
            return 0;

        const Vehicle& v = node->data;
        int id = v.registrationID;
        int count = 0;

        if (id > low)
            count += findRange(node->left, low, high, show);

        if (id >= low && id <= high)
        {
            count++;
            if (show)
                std::cout << id << " " << v.ownerName << " "
                          << v.vehicleName << " " << v.modelYear << '\n';
        }

        if (id < high)
            count += findRange(node->right, low, high, show);

        return count;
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

    bool remove(int id)
    {
        bool removed = false;
        root = deleteNode(root, id, removed);
        return removed;
    }

    bool update(const Vehicle& v)
    {
        Vehicle* found = search(v.registrationID);
        if (found == nullptr)
            return false;

        *found = v;
        return true;
    }

    int rangeSearch(int low, int high, bool show = false) const
    {
        if (low > high)
            return 0;

        return findRange(root, low, high, show);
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
