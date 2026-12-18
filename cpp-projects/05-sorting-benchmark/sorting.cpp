// Compare sorting algorithms on random data and measure running time
#include <algorithm>
#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using namespace chrono;

void bubbleSort(vector<int>& a) {
    for (size_t i = 0; i + 1 < a.size(); i++) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < a.size() - i; j++)
            if (a[j] > a[j + 1]) { swap(a[j], a[j + 1]); swapped = true; }
        if (!swapped) break;
    }
}

void insertionSort(vector<int>& a) {
    for (size_t i = 1; i < a.size(); i++) {
        int key = a[i]; int j = (int)i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

void merge(vector<int>& a, int l, int m, int r) {
    vector<int> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) tmp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    copy(tmp.begin(), tmp.end(), a.begin() + l);
}
void mergeSortRec(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSortRec(a, l, m); mergeSortRec(a, m + 1, r); merge(a, l, m, r);
}
void mergeSort(vector<int>& a) { mergeSortRec(a, 0, (int)a.size() - 1); }

int partition(vector<int>& a, int lo, int hi) {
    int pivot = a[hi], i = lo - 1;
    for (int j = lo; j < hi; j++) if (a[j] < pivot) swap(a[++i], a[j]);
    swap(a[i + 1], a[hi]);
    return i + 1;
}
void quickSortRec(vector<int>& a, int lo, int hi) {
    if (lo < hi) { int p = partition(a, lo, hi); quickSortRec(a, lo, p - 1); quickSortRec(a, p + 1, hi); }
}
void quickSort(vector<int>& a) { quickSortRec(a, 0, (int)a.size() - 1); }

int binarySearch(const vector<int>& a, int target) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        (a[mid] < target) ? lo = mid + 1 : hi = mid - 1;
    }
    return -1;
}

int main() {
    mt19937 rng(42);
    uniform_int_distribution<int> dist(1, 1000000);

    struct Algo { string name; function<void(vector<int>&)> fn; };
    vector<Algo> algos = {
        {"Bubble Sort", bubbleSort}, {"Insertion Sort", insertionSort},
        {"Merge Sort", mergeSort}, {"Quick Sort", quickSort},
        {"std::sort", [](vector<int>& a) { sort(a.begin(), a.end()); }},
    };

    for (int n : {1000, 5000, 20000}) {
        vector<int> base(n);
        for (int& x : base) x = dist(rng);
        cout << "\nn = " << n << "\n";
        for (auto& al : algos) {
            vector<int> a = base;
            auto t0 = high_resolution_clock::now();
            al.fn(a);
            double ms = duration<double, milli>(high_resolution_clock::now() - t0).count();
            cout << "  " << left << setw(16) << al.name << fixed << setprecision(3) << ms << " ms"
                 << (is_sorted(a.begin(), a.end()) ? "" : "  [NOT SORTED!]") << "\n";
        }
    }

    vector<int> sorted = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    cout << "\nBinary search for 23 -> index " << binarySearch(sorted, 23) << "\n";
    return 0;
}
