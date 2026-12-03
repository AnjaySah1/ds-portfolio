#ifndef SORT_H
#define SORT_H

#include <vector>
#include <functional>
#include <cstddef>

// Sorts v[lo, hi) using tmp as scratch space.
template <typename T, typename Compare>
void mergeSortRange(std::vector<T>& v, std::vector<T>& tmp,
            std::size_t lo, std::size_t hi, Compare less) {
    if (hi - lo < 2) return;

    std::size_t mid = lo + (hi - lo) / 2;
    mergeSortRange(v, tmp, lo, mid, less);
    mergeSortRange(v, tmp, mid, hi, less);

    // Merge the two sorted halves into tmp.
    // Take from the right only if it is strictly smaller, which keeps the sort  stable.
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
    if (less(v[j], v[i])) tmp[k++] = v[j++];
    else              tmp[k++] = v[i++];
    }
    while (i < mid) tmp[k++] = v[i++];
    while (j < hi)  tmp[k++] = v[j++];

    for (k = lo; k < hi; ++k) v[k] = tmp[k];
}

// Merge sort with a custom comparison, e.h. mergeSort(v, [](a, b){ return a.dist < b.dist; });
template <typename T, typename Compare>
void mergeSort(std::vector<T>& v, Compare less) {
    std::vector<T> tmp(v);  // scratch copy,same size as v
    mergeSortRange(v, tmp, 0, v.size(), less);
}

// Default version: smallest to largest using operator<.
template <typename T>
void mergeSort(std::vector<T>& v) {
    mergeSort(v, std::less<T>());
}

#endif

