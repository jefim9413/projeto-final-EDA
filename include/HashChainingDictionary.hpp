#ifndef HASH_CHAINING_DICTIONARY_HPP
#define HASH_CHAINING_DICTIONARY_HPP

#include "Dictionary.hpp"

#include <functional>
#include <utility>
#include <vector>

template <
    typename Key,
    typename Value,
    typename Hash = std::hash<Key>,
    typename KeyEqual = std::equal_to<Key>
>
class HashChainingDictionary : public Dictionary<Key, Value> {
private:
    struct Node {
        Key key;
        Value value;
        Node* next;

        Node(const Key& k, const Value& v)
            : key(k), value(v), next(nullptr) {}
    };

    std::vector<Node*> buckets;
    std::size_t total;
    float maxLoadFactor;
    Hash hashFunction;
    KeyEqual keyEqual;

    std::size_t indexFor(const Key& key) const {
        return hashFunction(key) % buckets.size();
    }

    float loadFactorAfterInsert() const {
        return static_cast<float>(total + 1) / static_cast<float>(buckets.size());
    }

    void rehash(std::size_t newSize) {
        std::vector<Node*> newBuckets(newSize, nullptr);

        for (Node* head : buckets) {
            Node* current = head;

            while (current != nullptr) {
                Node* nextNode = current->next;
                std::size_t newIndex = hashFunction(current->key) % newBuckets.size();

                current->next = newBuckets[newIndex];
                newBuckets[newIndex] = current;

                current = nextNode;
            }
        }

        buckets = std::move(newBuckets);
    }

    Node* findNode(const Key& key) const {
        std::size_t index = indexFor(key);
        Node* current = buckets[index];

        while (current != nullptr) {
            if (keyEqual(current->key, key)) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

public:
    explicit HashChainingDictionary(std::size_t initialSize = 17)
        : buckets(initialSize == 0 ? 17 : initialSize, nullptr),
          total(0),
          maxLoadFactor(0.75f),
          hashFunction(Hash()),
          keyEqual(KeyEqual()) {}

    HashChainingDictionary(const HashChainingDictionary&) = delete;
    HashChainingDictionary& operator=(const HashChainingDictionary&) = delete;

    ~HashChainingDictionary() override {
        clear();
    }

    bool insert(const Key& key, const Value& value) override {
        if (contains(key)) {
            return false;
        }

        if (loadFactorAfterInsert() > maxLoadFactor) {
            rehash(buckets.size() * 2 + 1);
        }

        std::size_t index = indexFor(key);

        Node* newNode = new Node(key, value);
        newNode->next = buckets[index];
        buckets[index] = newNode;

        total++;

        return true;
    }

    bool update(const Key& key, const Value& value) override {
        Node* node = findNode(key);

        if (node == nullptr) {
            return false;
        }

        node->value = value;

        return true;
    }

    bool remove(const Key& key) override {
        std::size_t index = indexFor(key);
        Node* current = buckets[index];
        Node* previous = nullptr;

        while (current != nullptr) {
            if (keyEqual(current->key, key)) {
                if (previous == nullptr) {
                    buckets[index] = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                total--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    bool contains(const Key& key) const override {
        return findNode(key) != nullptr;
    }

    Value* get(const Key& key) override {
        Node* node = findNode(key);

        if (node == nullptr) {
            return nullptr;
        }

        return &node->value;
    }

    const Value* get(const Key& key) const override {
        Node* node = findNode(key);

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
        for (Node*& head : buckets) {
            Node* current = head;

            while (current != nullptr) {
                Node* nextNode = current->next;
                delete current;
                current = nextNode;
            }

            head = nullptr;
        }

        total = 0;
    }

    std::vector<std::pair<Key, Value>> items() const override {
        std::vector<std::pair<Key, Value>> result;

        for (Node* head : buckets) {
            Node* current = head;

            while (current != nullptr) {
                result.push_back({current->key, current->value});
                current = current->next;
            }
        }

        return result;
    }
};

#endif