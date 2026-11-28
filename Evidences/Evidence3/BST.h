// Cesar Cardenas - A00844803
#ifndef BST_H
#define BST_H

#include <cstdint>
#include <string>
#include <vector>

using namespace std;

struct IPCount {
    uint32_t number;
    string ip;
    int count;
};

struct IPNode {
    uint32_t number;
    string ip;
    int count;
    IPNode* left;
    IPNode* right;

    IPNode(uint32_t value, const string& text) {
        number = value;
        ip = text;
        count = 1;
        left = nullptr;
        right = nullptr;
    }
};

struct IPCountPriority {
    bool operator()(const IPCount& a, const IPCount& b) const {
        if (a.count != b.count) return a.count > b.count;
        return a.number < b.number;
    }
};

class BST {
private:
    IPNode* root;
    int nodeCount;

    void insertNode(IPNode*& node, uint32_t number, const string& ip) {
        if (node == nullptr) {
            node = new IPNode(number, ip);
            nodeCount++;
        } else if (number == node->number) {
            node->count++;
        } else if (number < node->number) {
            insertNode(node->left, number, ip);
        } else {
            insertNode(node->right, number, ip);
        }
    }

    int getHeight(IPNode* node) const {
        if (node == nullptr) return -1;

        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);

        return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
    }

    void collect(IPNode* node, vector<IPCount>& values) const {
        if (node == nullptr) return;

        collect(node->left, values);

        IPCount item;
        item.number = node->number;
        item.ip = node->ip;
        item.count = node->count;
        values.push_back(item);

        collect(node->right, values);
    }

    void clear(IPNode* node) {
        if (node == nullptr) return;

        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() {
        root = nullptr;
        nodeCount = 0;
    }

    ~BST() {
        clear(root);
    }

    void insert(uint32_t number, const string& ip) {
        insertNode(root, number, ip);
    }

    int search(uint32_t number, long long& comparisons) const {
        IPNode* current = root;
        comparisons = 0;

        while (current != nullptr) {
            comparisons++;

            if (number == current->number) return current->count;
            if (number < current->number) current = current->left;
            else current = current->right;
        }

        return 0;
    }

    int size() const {
        return nodeCount;
    }

    int height() const {
        return getHeight(root);
    }

    void getAll(vector<IPCount>& values) const {
        values.clear();
        collect(root, values);
    }
};

#endif