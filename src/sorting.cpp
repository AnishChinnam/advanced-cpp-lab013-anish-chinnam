#include "project/sorting.h"

#include <algorithm>
#include <iterator>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    auto result = values;
    if (!result.empty()) {
        mergeSortRecursive(result, 0, result.size() - 1);
    }
    return result;
}

std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    auto result = values;
    if (!result.empty()) {
        quickSortRecursive(result, 0, static_cast<std::ptrdiff_t>(result.size() - 1));
    }
    return result;
}

bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

void SortingAlgorithms::mergeSortRecursive(std::vector<int>& values, std::size_t left, std::size_t right) {
    if (left >= right) {
        return;
    }
    const auto mid = left + (right - left) / 2;
    mergeSortRecursive(values, left, mid);
    mergeSortRecursive(values, mid + 1, right);
    merge(values, left, mid, right);
}

void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {
    std::vector<int> merged;
    merged.reserve(right - left + 1);
    const auto first = values.begin() + left;
    const auto middle = values.begin() + mid + 1;
    const auto end = values.begin() + right + 1;

    // A tie comes from the left half first, preserving the original order.
    std::merge(first, middle, middle, end, std::back_inserter(merged));
    std::copy(merged.begin(), merged.end(), first);
}

void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, std::ptrdiff_t low, std::ptrdiff_t high) {
    while (low < high) {
        const auto pivot = partition(values, low, high);

        // Recurse on the smaller side so even skewed partitions use a shallow stack.
        if (pivot - low < high - pivot) {
            quickSortRecursive(values, low, pivot - 1);
            low = pivot + 1;
        } else {
            quickSortRecursive(values, pivot + 1, high);
            high = pivot - 1;
        }
    }
}

std::ptrdiff_t SortingAlgorithms::partition(std::vector<int>& values, std::ptrdiff_t low, std::ptrdiff_t high) {
    std::swap(values[low + (high - low) / 2], values[high]);
    const int pivot = values[high];
    auto boundary = low;

    // Entries before boundary are smaller than the pivot.
    for (auto i = low; i < high; ++i) {
        if (values[i] < pivot) {
            std::swap(values[i], values[boundary++]);
        }
    }
    std::swap(values[boundary], values[high]);
    return boundary;
}
