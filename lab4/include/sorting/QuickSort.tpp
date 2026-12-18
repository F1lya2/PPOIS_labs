#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <utility>
#include <vector>

namespace sorting {

namespace detail {

template<class Iterator, class Compare>
void quickSortImpl(Iterator first, Iterator last, Compare& before)
{
    while (last - first > 1) {
        const auto pivot = last - 1;
        std::iter_swap(first + (last - first) / 2, pivot);

        const auto equalBegin = std::partition(first, pivot,
            [&](const auto& value) { return before(value, *pivot); });
        const auto equalEnd = std::partition(equalBegin, pivot,
            [&](const auto& value) { return !before(*pivot, value); });
        std::iter_swap(equalEnd, pivot);
        const auto greaterBegin = equalEnd + 1;

        // Recurse on the shorter partition to bound stack usage.
        if (equalBegin - first < last - greaterBegin) {
            quickSortImpl(first, equalBegin, before);
            first = greaterBegin;
        } else {
            quickSortImpl(greaterBegin, last, before);
            last = equalBegin;
        }
    }
}

} // namespace detail

/** @brief Sort a random-access range in place using three-way quicksort. */
template<class Iterator, class Compare = std::less<>>
void quickSort(Iterator first, Iterator last, Compare before = {})
{
    if (first != last) {
        detail::quickSortImpl(first, last, before);
    }
}

/** @brief Sort a built-in array with an optional strict weak ordering. */
template<class T, std::size_t Size, class Compare = std::less<>>
void quickSort(T (&values)[Size], Compare before = {})
{
    quickSort(std::begin(values), std::end(values), std::move(before));
}

/** @brief Sort a standard vector with an optional strict weak ordering. */
template<class T, class Allocator, class Compare = std::less<>>
void quickSort(std::vector<T, Allocator>& values, Compare before = {})
{
    quickSort(values.begin(), values.end(), std::move(before));
}

} // namespace sorting
