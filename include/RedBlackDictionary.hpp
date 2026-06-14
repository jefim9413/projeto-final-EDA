#ifndef RED_BLACK_DICTIONARY_HPP
#define RED_BLACK_DICTIONARY_HPP

#include "Dictionary.hpp"

#include <functional>
#include <stack>
#include <utility>
#include <vector>

template <typename Key, typename Value, typename Compare = std::less<Key>>
class RedBlackDictionary : public Dictionary<Key, Value> {
private:
    struct Node {
        Key key;
        Value value;
        bool red;
        Node* left;
        Node* right;
        Node* parent;

        Node(const Key& k, const Value& v)
            : key(k), value(v), red(true), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root;
    std::size_t total;
    Compare comp;

    bool equal(const Key& a, const Key& b) const {
        return !comp(a, b) && !comp(b, a);
    }

    bool isRed(Node* node) const {
        return node != nullptr && node->red;
    }

    bool isBlack(Node* node) const {
        return node == nullptr || !node->red;
    }

    void setRed(Node* node) {
        if (node != nullptr) {
            node->red = true;
        }
    }

    void setBlack(Node* node) {
        if (node != nullptr) {
            node->red = false;
        }
    }

    Node* searchNode(const Key& key) const {
        Node* current = root;

        while (current != nullptr) {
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
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }

        return node;
    }

    void rotateLeft(Node* node) {
        Node* newRoot = node->right;

        if (newRoot == nullptr) {
            return;
        }

        node->right = newRoot->left;

        if (newRoot->left != nullptr) {
            newRoot->left->parent = node;
        }

        newRoot->parent = node->parent;

        if (node->parent == nullptr) {
            root = newRoot;
        } else if (node == node->parent->left) {
            node->parent->left = newRoot;
        } else {
            node->parent->right = newRoot;
        }

        newRoot->left = node;
        node->parent = newRoot;
    }

    void rotateRight(Node* node) {
        Node* newRoot = node->left;

        if (newRoot == nullptr) {
            return;
        }

        node->left = newRoot->right;

        if (newRoot->right != nullptr) {
            newRoot->right->parent = node;
        }

        newRoot->parent = node->parent;

        if (node->parent == nullptr) {
            root = newRoot;
        } else if (node == node->parent->right) {
            node->parent->right = newRoot;
        } else {
            node->parent->left = newRoot;
        }

        newRoot->right = node;
        node->parent = newRoot;
    }

    void fixInsert(Node* node) {
        while (node != root && isRed(node->parent)) {
            Node* parent = node->parent;
            Node* grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                if (isRed(uncle)) {
                    setBlack(parent);
                    setBlack(uncle);
                    setRed(grandparent);
                    node = grandparent;
                } else {
                    if (node == parent->right) {
                        node = parent;
                        rotateLeft(node);
                        parent = node->parent;
                        grandparent = parent->parent;
                    }

                    setBlack(parent);
                    setRed(grandparent);
                    rotateRight(grandparent);
                }
            } else {
                Node* uncle = grandparent->left;

                if (isRed(uncle)) {
                    setBlack(parent);
                    setBlack(uncle);
                    setRed(grandparent);
                    node = grandparent;
                } else {
                    if (node == parent->left) {
                        node = parent;
                        rotateRight(node);
                        parent = node->parent;
                        grandparent = parent->parent;
                    }

                    setBlack(parent);
                    setRed(grandparent);
                    rotateLeft(grandparent);
                }
            }
        }

        setBlack(root);
    }

    void transplant(Node* oldNode, Node* newNode) {
        if (oldNode->parent == nullptr) {
            root = newNode;
        } else if (oldNode == oldNode->parent->left) {
            oldNode->parent->left = newNode;
        } else {
            oldNode->parent->right = newNode;
        }

        if (newNode != nullptr) {
            newNode->parent = oldNode->parent;
        }
    }

    void fixRemove(Node* node, Node* parent) {
        while (node != root && isBlack(node)) {
            if (parent == nullptr) {
                break;
            }

            if (node == parent->left) {
                Node* sibling = parent->right;

                if (isRed(sibling)) {
                    setBlack(sibling);
                    setRed(parent);
                    rotateLeft(parent);
                    sibling = parent->right;
                }

                if (isBlack(sibling ? sibling->left : nullptr) &&
                    isBlack(sibling ? sibling->right : nullptr)) {
                    setRed(sibling);
                    node = parent;
                    parent = node->parent;
                } else {
                    if (isBlack(sibling ? sibling->right : nullptr)) {
                        setBlack(sibling ? sibling->left : nullptr);
                        setRed(sibling);
                        rotateRight(sibling);
                        sibling = parent->right;
                    }

                    if (sibling != nullptr) {
                        sibling->red = parent->red;
                    }

                    setBlack(parent);
                    setBlack(sibling ? sibling->right : nullptr);
                    rotateLeft(parent);

                    node = root;
                    parent = nullptr;
                }
            } else {
                Node* sibling = parent->left;

                if (isRed(sibling)) {
                    setBlack(sibling);
                    setRed(parent);
                    rotateRight(parent);
                    sibling = parent->left;
                }

                if (isBlack(sibling ? sibling->left : nullptr) &&
                    isBlack(sibling ? sibling->right : nullptr)) {
                    setRed(sibling);
                    node = parent;
                    parent = node->parent;
                } else {
                    if (isBlack(sibling ? sibling->left : nullptr)) {
                        setBlack(sibling ? sibling->right : nullptr);
                        setRed(sibling);
                        rotateLeft(sibling);
                        sibling = parent->left;
                    }

                    if (sibling != nullptr) {
                        sibling->red = parent->red;
                    }

                    setBlack(parent);
                    setBlack(sibling ? sibling->left : nullptr);
                    rotateRight(parent);

                    node = root;
                    parent = nullptr;
                }
            }
        }

        setBlack(node);
    }

public:
    RedBlackDictionary() : root(nullptr), total(0), comp(Compare()) {}

    RedBlackDictionary(const RedBlackDictionary&) = delete;
    RedBlackDictionary& operator=(const RedBlackDictionary&) = delete;

    ~RedBlackDictionary() override {
        clear();
    }

    bool insert(const Key& key, const Value& value) override {
        Node* parent = nullptr;
        Node* current = root;

        while (current != nullptr) {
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

        Node* newNode = new Node(key, value);
        newNode->parent = parent;

        if (parent == nullptr) {
            root = newNode;
        } else if (comp(key, parent->key)) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }

        total++;
        fixInsert(newNode);

        return true;
    }

    bool update(const Key& key, const Value& value) override {
        Node* node = searchNode(key);

        if (node == nullptr) {
            return false;
        }

        node->value = value;

        return true;
    }

    bool remove(const Key& key) override {
        Node* node = searchNode(key);

        if (node == nullptr) {
            return false;
        }

        Node* removedNode = node;
        bool removedColorRed = removedNode->red;
        Node* replacement = nullptr;
        Node* replacementParent = nullptr;

        if (node->left == nullptr) {
            replacement = node->right;
            replacementParent = node->parent;
            transplant(node, node->right);
        } else if (node->right == nullptr) {
            replacement = node->left;
            replacementParent = node->parent;
            transplant(node, node->left);
        } else {
            removedNode = minNode(node->right);
            removedColorRed = removedNode->red;
            replacement = removedNode->right;

            if (removedNode->parent == node) {
                replacementParent = removedNode;

                if (replacement != nullptr) {
                    replacement->parent = removedNode;
                }
            } else {
                replacementParent = removedNode->parent;
                transplant(removedNode, removedNode->right);

                removedNode->right = node->right;
                removedNode->right->parent = removedNode;
            }

            transplant(node, removedNode);

            removedNode->left = node->left;
            removedNode->left->parent = removedNode;
            removedNode->red = node->red;
        }

        delete node;
        total--;

        if (!removedColorRed) {
            fixRemove(replacement, replacementParent);
        }

        return true;
    }

    bool contains(const Key& key) const override {
        return searchNode(key) != nullptr;
    }

    Value* get(const Key& key) override {
        Node* node = searchNode(key);

        if (node == nullptr) {
            return nullptr;
        }

        return &node->value;
    }

    const Value* get(const Key& key) const override {
        Node* node = searchNode(key);

        if (node == nullptr) {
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

        if (root != nullptr) {
            nodes.push(root);
        }

        while (!nodes.empty()) {
            Node* current = nodes.top();
            nodes.pop();

            if (current->left != nullptr) {
                nodes.push(current->left);
            }

            if (current->right != nullptr) {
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

        while (current != nullptr || !nodes.empty()) {
            while (current != nullptr) {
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