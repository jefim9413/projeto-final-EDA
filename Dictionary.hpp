#ifndef DICTIONARY_HPP
#define DICTIONARY_HPP

#include <cstddef>
#include <utility>
#include <vector>

template <typename Key, typename Value>
class Dictionary {
public:
    virtual ~Dictionary() = default;

    virtual bool insert(const Key& key, const Value& value) = 0;

    virtual bool update(const Key& key, const Value& value) = 0;

    virtual bool remove(const Key& key) = 0;

    virtual bool contains(const Key& key) const = 0;

    virtual Value* get(const Key& key) = 0;

    virtual const Value* get(const Key& key) const = 0;

    virtual std::size_t size() const = 0;

    virtual bool empty() const = 0;

    virtual void clear() = 0;

    virtual std::vector<std::pair<Key, Value>> items() const = 0;
};

#endif