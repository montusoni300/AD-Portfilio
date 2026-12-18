# Sorting Algorithms Benchmark
Implements Bubble, Insertion, Merge and Quick Sort plus Binary Search, then times them
against `std::sort` on random arrays of growing size.

**Concepts:** time complexity (O(n^2) vs O(n log n)), recursion, `<chrono>`, `std::function`
**Build:** `g++ -O2 -std=c++17 sorting.cpp -o sorting && ./sorting`

## Results
Paste your own timing table here and explain why O(n^2) algorithms slow down so fast.
