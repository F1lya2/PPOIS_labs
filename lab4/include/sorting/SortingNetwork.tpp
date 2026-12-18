#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <utility>
#include <vector>

namespace sorting {

/** @brief Apply an odd-even transposition network to a random-access range.
 *  @details The compared index pairs depend only on the input length and stage.
 */
template<class Iterator, class Compare = std::less<>>
void networkSort(Iterator first, Iterator last, Compare before = {})
{
    if (first == last) {
        return;
    }
    using Difference = typename std::iterator_traits<Iterator>::difference_type;
    const Difference size = last - first;
    for (Difference stage = 0; stage < size; ++stage) {
        for (Difference left = stage % 2; left < size - 1; left += 2) {
            const auto right = left + 1;
            if (before(*(first + right), *(first + left))) {
                std::iter_swap(first + left, first + right);
            }
        }
    }
}

/** @brief Apply the sorting network to a built-in array. */
template<class T, std::size_t Size, class Compare = std::less<>>
void networkSort(T (&values)[Size], Compare before = {})
{
    networkSort(std::begin(values), std::end(values), std::move(before));
}

/** @brief Apply the sorting network to a standard vector. */
template<class T, class Allocator, class Compare = std::less<>>
void networkSort(std::vector<T, Allocator>& values, Compare before = {})
{
    networkSort(values.begin(), values.end(), std::move(before));
}

} // namespace sorting
