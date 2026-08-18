#pragma once

#include <list>
#include <unordered_map>
#include <optional>
#include <utility>

namespace NovaCompute::core {

template <typename Key, typename Value>
class LRUCache {
public:
    explicit LRUCache(std::size_t capacity)
        : capacity_(capacity) {}

    void put(const Key& key, const Value& value) {
        auto it = index_.find(key);

        if (it != index_.end()) {
            it->second->second = value;
            touch(it->second);
            return;
        }

        entries_.emplace_front(key, value);
        index_[key] = entries_.begin();

        if (entries_.size() > capacity_) {
            auto last = entries_.end();
            --last;
            index_.erase(last->first);
            entries_.pop_back();
        }
    }

    std::optional<Value> get(const Key& key) {
        auto it = index_.find(key);

        if (it == index_.end()) {
            return std::nullopt;
        }

        touch(it->second);
        return it->second->second;
    }

    bool contains(const Key& key) const {
        return index_.find(key) != index_.end();
    }

    std::size_t size() const noexcept {
        return entries_.size();
    }

    void clear() {
        entries_.clear();
        index_.clear();
    }

private:
    using Entry = std::pair<Key, Value>;
    using List = std::list<Entry>;
    using Iterator = typename List::iterator;

    void touch(Iterator iterator) {
        entries_.splice(entries_.begin(), entries_, iterator);
    }

    std::size_t capacity_;
    List entries_;
    std::unordered_map<Key, Iterator> index_;
};

}
