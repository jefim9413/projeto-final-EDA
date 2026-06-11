#ifndef AVL_DICTIONARY_HPP
#define AVL_DICTIONARY_HPP

#include "Dictionary.hpp"

#include <algorithm>
#include <functional>
#include <stack>
#include <utility>
#include <vector>

template <typename Key, typename Value, typename Compare = std::less<Key>>
class AVLDictionary : public Dictionary<Key, Value> {
private:
    struct Node {
        Key key;
        Value value;
        Node* left;
        Node* right;
        Node* parent;
        int height;

        Node(const Key& k, const Value& v, Node* p = nullptr)
            : key(k), value(v), left(nullptr), right(nullptr), parent(p), height(1) {}
    };

    Node* root;
    std::size_t total;
    Compare comp;

    bool equal(const Key& a, const Key& b) const {
        return !comp(a, b) && !comp(b, a);
    }

    int nodeHeight(Node* node) const {
        return node ? node->height : 0;
    }

    void updateHeight(Node* node) {
        if (node) {
            int leftHeight = nodeHeight(node->left);
            int rightHeight = nodeHeight(node->right);
            node->height = 1 + std::max(leftHeight, rightHeight);
        }
    }

    int balance(Node* node) const {
        return node ? nodeHeight(node->left) - nodeHeight(node->right) : 0;
    }

    void connectParent(Node* oldNode, Node* newNode) {
        Node* parent = oldNode->parent;

        if (!parent) {
            root = newNode;
        } else if (parent->left == oldNode) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }

        if (newNode) {
            newNode->parent = parent;
        }
    }

    Node* rotateLeft(Node* node) {
        Node* newRoot = node->right;
        Node* movedSubtree = newRoot->left;

        connectParent(node, newRoot);

        newRoot->left = node;
        node->parent = newRoot;

        node->right = movedSubtree;
        if (movedSubtree) {
            movedSubtree->parent = node;
        }

        updateHeight(node);
        updateHeight(newRoot);

        return newRoot;
    }

    Node* rotateRight(Node* node) {
        Node* newRoot = node->left;
        Node* movedSubtree = newRoot->right;

        connectParent(node, newRoot);

        newRoot->right = node;
        node->parent = newRoot;

        node->left = movedSubtree;
        if (movedSubtree) {
            movedSubtree->parent = node;
        }

        updateHeight(node);
        updateHeight(newRoot);

        return newRoot;
    }

    Node* fixBalance(Node* node) {
        updateHeight(node);

        if (balance(node) > 1) {
            if (balance(node->left) < 0) {
                rotateLeft(node->left);
            }

            return rotateRight(node);
        }

        if (balance(node) < -1) {
            if (balance(node->right) > 0) {
                rotateRight(node->right);
            }

            return rotateLeft(node);
        }

        return node;
    }

    void fixUp(Node* node) {
        while (node) {
            Node* fixed = fixBalance(node);
            node = fixed->parent;
        }
    }

    Node* searchNode(const Key& key) const {
        Node* current = root;

        while (current) {
            if (equal(key, current->key)) {
                return current;
            }

            if (comp(key, current->key)) {
                current = current->left;
            } else {
                current = current->right;
            }
        }

        return nullptr;
    }

    Node* minNode(Node* node) const {
        while (node && node->left) {
            node = node->left;
        }

        return node;
    }

public:
    AVLDictionary() : root(nullptr), total(0), comp(Compare()) {}

    AVLDictionary(const AVLDictionary&) = delete;
    AVLDictionary& operator=(const AVLDictionary&) = delete;

    ~AVLDictionary() override {
        clear();
    }

    bool insert(const Key& key, const Value& value) override {
        if (!root) {
            root = new Node(key, value);
            total++;
            return true;
        }

        Node* current = root;
        Node* parent = nullptr;

        while (current) {
            parent = current;

            if (equal(key, current->key)) {
                return false;
            }

            if (comp(key, current->key)) {
                current = current->left;
            } else {
                current = current->right;
            }
        }

        Node* newNode = new Node(key, value, parent);

        if (comp(key, parent->key)) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }

        total++;
        fixUp(parent);

        return true;
    }

    bool update(const Key& key, const Value& value) override {
        Node* node = searchNode(key);

        if (!node) {
            return false;
        }

        node->value = value;
        return true;
    }

    bool remove(const Key& key) override {
        Node* node = searchNode(key);

        if (!node) {
            return false;
        }

        if (node->left && node->right) {
            Node* successor = minNode(node->right);
            node->key = successor->key;
            node->value = successor->value;
            node = successor;
        }

        Node* child = node->left ? node->left : node->right;
        Node* parent = node->parent;

        if (child) {
            child->parent = parent;
        }

        if (!parent) {
            root = child;
        } else if (parent->left == node) {
            parent->left = child;
        } else {
            parent->right = child;
        }

        delete node;
        total--;

        fixUp(parent);

        return true;
    }

    bool contains(const Key& key) const override {
        return searchNode(key) != nullptr;
    }

    Value* get(const Key& key) override {
        Node* node = searchNode(key);

        if (!node) {
            return nullptr;
        }

        return &node->value;
    }

    const Value* get(const Key& key) const override {
        Node* node = searchNode(key);

        if (!node) {
            return nullptr;
        }

        return &node->value;
    }

    std::size_t size() const override {
        return total;
    }

    bool empty() const override {
        return total == 0;
    }

    void clear() override {
        std::stack<Node*> nodes;

        if (root) {
            nodes.push(root);
        }

        while (!nodes.empty()) {
            Node* current = nodes.top();
            nodes.pop();

            if (current->left) {
                nodes.push(current->left);
            }

            if (current->right) {
                nodes.push(current->right);
            }

            delete current;
        }

        root = nullptr;
        total = 0;
    }

    std::vector<std::pair<Key, Value>> items() const override {
        std::vector<std::pair<Key, Value>> result;
        std::stack<Node*> nodes;
        Node* current = root;

        while (current || !nodes.empty()) {
            while (current) {
                nodes.push(current);
                current = current->left;
            }

            current = nodes.top();
            nodes.pop();

            result.push_back({current->key, current->value});

            current = current->right;
        }

        return result;
    }
};

#endif