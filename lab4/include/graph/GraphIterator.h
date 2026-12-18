#pragma once

#include "exceptions.h"

#include <cstddef>
#include <iterator>
#include <memory>
#include <type_traits>
#include <utility>

namespace lab { template<class T> class WirthGraph; }

namespace lab::detail {

/** @brief Traverse a graph list while exposing only a read-only projection. */
template<class List, class Projection, bool IsConst>
class GraphIterator {
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = typename Projection::value_type;
    using difference_type = std::ptrdiff_t;
    using reference = const value_type&;
    using pointer = const value_type*;

    GraphIterator() = default;

    template<bool OtherConst, std::enable_if_t<IsConst && !OtherConst, int> = 0>
    GraphIterator(const GraphIterator<List, Projection, OtherConst>& other)
        : list_(other.list_), position_(other.position_), revision_(other.revision_),
          observedRevision_(other.observedRevision_) {}

    /** @brief Access the element at the current position. */
    reference operator*() const;

    pointer operator->() const { return std::addressof(**this); }

    GraphIterator& operator++()
    {
        requireCurrent();
        if (position_ == list_->end()) {
            throw GraphError("Cannot advance a past-the-end iterator");
        }
        ++position_;
        return *this;
    }

    GraphIterator operator++(int)
    {
        auto previous = *this;
        ++*this;
        return previous;
    }

    GraphIterator& operator--()
    {
        requireCurrent();
        if (position_ == list_->begin()) {
            throw GraphError("Cannot move before the first element");
        }
        --position_;
        return *this;
    }

    GraphIterator operator--(int)
    {
        auto previous = *this;
        --*this;
        return previous;
    }

    template<bool OtherConst>
    bool operator==(const GraphIterator<List, Projection, OtherConst>& other) const;

    template<bool OtherConst>
    bool operator!=(const GraphIterator<List, Projection, OtherConst>& other) const;

private:
    template<class, class, bool> friend class GraphIterator;
    template<class> friend class lab::WirthGraph;

    using Position = typename List::const_iterator;

    GraphIterator(const List& list, Position position, const std::size_t& revision)
        : list_(&list), position_(position), revision_(&revision), observedRevision_(revision) {}

    void requireCurrent() const;

    Position positionIn(const List& list) const;

    const List* list_{};
    Position position_{};
    const std::size_t* revision_{};
    std::size_t observedRevision_{};
};

} // namespace lab::detail

#include "GraphIterator.tpp"
