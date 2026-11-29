#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>
//based on textbook chapter 11 pseudocodes
std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    if (isSorted(values)) return values;
    std::vector<int> sortit = values;
    mergeSortRecursive(sortit, 0, values.size() -1);
    return sortit;
    //throw std::logic_error("Student implementation required: mergeSort");
}

std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    if (isSorted(values)) return values;
    std::vector<int> sortit = values;
    quickSortRecursive(sortit, 0, values.size() -1);
    return sortit;
    //throw std::logic_error("Student implementation required: quickSort");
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
    std::size_t mid = left+(right-left)/2;
    if (mid == left) { // 0, 1, or 2 elements
        if (values[right] < values[left]) std::swap(values[right], values[left]);
        return;
    }
    mergeSortRecursive(values, left, mid); //sort or split
    mergeSortRecursive(values, mid+1, right);
    merge(values, left, mid, right); //merge sorted halves
    return;
    //throw std::logic_error("Student implementation required: mergeSortRecursive");
}

void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {
    //left half: left to mid indices, right half: mid+1 to right indices
    std::vector<int> sorted;
    std::size_t i = left;
    std::size_t j = mid+1;
    while (i < mid+1 && j < right+1) {
        if (values[i] < values[j]) {
            sorted.push_back(values[i]);
            i++;
        } else {
            sorted.push_back(values[j]);
            j++;
        }
    }
    while (i < mid+1) {sorted.push_back(values[i]); i++;} //remaining values
    while (j < right+1) {sorted.push_back(values[j]); j++;}
    for (i = left; i < right+1; i++) values[i] = sorted[i-left];
    return;
    //throw std::logic_error("Student implementation required: merge");
}

void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, int low, int high) {
    if (high - low < 1) return;
    int Eindex = partition(values, low, high);
    quickSortRecursive(values, low, Eindex-1);
    quickSortRecursive(values, Eindex+1, high);
    return;
    //throw std::logic_error("Student implementation required: quickSortRecursive");
}

int SortingAlgorithms::partition(std::vector<int>& values, int low, int high) {
    if (low >= high) return low;
    int E = values[high];
    int left = low;
    int right = high - 1;
    while (left <= right) {
        while (left <= right && values[left] <= E) {left++;}
        while (right >= left && values[right] >= E) {right--;}
        if (left < right) std::swap(values[left], values[right]);
    } 
    std::swap(values[left], values[high]);
    return left;
    //throw std::logic_error("Student implementation required: partition");
}
