#pragma once
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

namespace netops {

// Generic STL-backed repository for Alerts, Incidents, or any entity with getId()
template <typename T>
class Repository {
public:
    void reserve(std::size_t n) { items_.reserve(n); }

    void add(const T& item) { items_.push_back(item); }
    void add(T&& item) { items_.emplace_back(std::move(item)); }

    const std::vector<T>& getAll() const noexcept { return items_; }
    std::vector<T>& getAllMutable() noexcept { return items_; }

    std::size_t size() const noexcept { return items_.size(); }
    bool empty() const noexcept { return items_.empty(); }
    void clear() noexcept { items_.clear(); }

    // Template method using STL std::find_if
    T* findById(const std::string& id) {
        auto it = std::find_if(items_.begin(), items_.end(),
            [&id](const T& item) { return item.getId() == id; });
        return (it != items_.end()) ? &(*it) : nullptr;
    }

    // Template method using STL std::copy_if + custom predicate/lambda
    template <typename Predicate>
    std::vector<T> filter(Predicate pred) const {
        std::vector<T> result;
        result.reserve(items_.size());
        std::copy_if(items_.begin(), items_.end(), std::back_inserter(result), pred);
        return result;
    }

    // Template method using STL std::count_if
    template <typename Predicate>
    std::size_t countWhere(Predicate pred) const {
        return static_cast<std::size_t>(std::count_if(items_.begin(), items_.end(), pred));
    }

private:
    std::vector<T> items_;
};

} // namespace netops
