#ifndef HASH_OPEN_ADDRESSING_DICTIONARY_HPP
#define HASH_OPEN_ADDRESSING_DICTIONARY_HPP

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
class HashOpenAddressingDictionary : public Dictionary<Key, Value> {
private:
    struct Entry {
        Key key;
        Value value;
        bool deleted;

        Entry(const Key& k, const Value& v)
            : key(k), value(v), deleted(false) {}
    };

    std::vector<Entry*> table;
    std::size_t total;
    std::size_t occupied;
    float maxLoadFactor;
    Hash hashFunction;
    KeyEqual keyEqual;

    std::size_t indexFor(const Key& key) const {
        return hashFunction(key) % table.size();
    }

    std::size_t nextIndex(std::size_t index) const {
        return (index + 1) % table.size();
    }

    float loadFactorAfterInsert() const {
        return static_cast<float>(occupied + 1) / static_cast<float>(table.size());
    }

    void placeEntry(Entry* entry) {
        std::size_t index = indexFor(entry->key);

        while (table[index] != nullptr) {
            index = nextIndex(index);
        }

        table[index] = entry;
    }

    void rehash(std::size_t newSize) {
        std::vector<Entry*> oldTable = std::move(table);

        table.clear();
        table.resize(newSize, nullptr);

        total = 0;
        occupied = 0;

        for (Entry* entry : oldTable) {
            if (entry != nullptr && !entry->deleted) {
                placeEntry(entry);
                total++;
                occupied++;
            } else if (entry != nullptr) {
                delete entry;
            }
        }
    }

    std::size_t findIndex(const Key& key) const {
        std::size_t index = indexFor(key);

        for (std::size_t i = 0; i < table.size(); i++) {
            Entry* entry = table[index];

            if (entry == nullptr) {
                return table.size();
            }

            if (!entry->deleted && keyEqual(entry->key, key)) {
                return index;
            }

            index = nextIndex(index);
        }

        return table.size();
    }

public:
    explicit HashOpenAddressingDictionary(std::size_t initialSize = 17)
        : table(initialSize == 0 ? 17 : initialSize, nullptr),
          total(0),
          occupied(0),
          maxLoadFactor(0.60f),
          hashFunction(Hash()),
          keyEqual(KeyEqual()) {}

    HashOpenAddressingDictionary(const HashOpenAddressingDictionary&) = delete;
    HashOpenAddressingDictionary& operator=(const HashOpenAddressingDictionary&) = delete;

    ~HashOpenAddressingDictionary() override {
        clear();
    }

    bool insert(const Key& key, const Value& value) override {
        if (contains(key)) {
            return false;
        }

        if (loadFactorAfterInsert() > maxLoadFactor) {
            rehash(table.size() * 2 + 1);
        }

        std::size_t index = indexFor(key);
        std::size_t firstDeleted = table.size();

        for (std::size_t i = 0; i < table.size(); i++) {
            Entry* entry = table[index];

            if (entry == nullptr) {
                if (firstDeleted != table.size()) {
                    table[firstDeleted]->key = key;
                    table[firstDeleted]->value = value;
                    table[firstDeleted]->deleted = false;
                    total++;
                    return true;
                }

                table[index] = new Entry(key, value);
                total++;
                occupied++;
                return true;
            }

            if (entry->deleted && firstDeleted == table.size()) {
                firstDeleted = index;
            }

            index = nextIndex(index);
        }

        if (firstDeleted != table.size()) {
            table[firstDeleted]->key = key;
            table[firstDeleted]->value = value;
            table[firstDeleted]->deleted = false;
            total++;
            return true;
        }

        rehash(table.size() * 2 + 1);
        return insert(key, value);
    }

    bool update(const Key& key, const Value& value) override {
        std::size_t index = findIndex(key);

        if (index == table.size()) {
            return false;
        }

        table[index]->value = value;
        return true;
    }

    bool remove(const Key& key) override {
        std::size_t index = findIndex(key);

        if (index == table.size()) {
            return false;
        }

        table[index]->deleted = true;
        total--;

        return true;
    }

    bool contains(const Key& key) const override {
        return findIndex(key) != table.size();
    }

    Value* get(const Key& key) override {
        std::size_t index = findIndex(key);

        if (index == table.size()) {
            return nullptr;
        }

        return &table[index]->value;
    }

    const Value* get(const Key& key) const override {
        std::size_t index = findIndex(key);

        if (index == table.size()) {
            return nullptr;
        }

        return &table[index]->value;
    }

    std::size_t size() const override {
        return total;
    }

    bool empty() const override {
        return total == 0;
    }

    void clear() override {
        for (Entry*& entry : table) {
            if (entry != nullptr) {
                delete entry;
                entry = nullptr;
            }
        }

        total = 0;
        occupied = 0;
    }

    std::vector<std::pair<Key, Value>> items() const override {
        std::vector<std::pair<Key, Value>> result;

        for (Entry* entry : table) {
            if (entry != nullptr && !entry->deleted) {
                result.push_back({entry->key, entry->value});
            }
        }

        return result;
    }
};

#endif