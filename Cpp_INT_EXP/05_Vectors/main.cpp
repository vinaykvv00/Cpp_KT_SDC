#include <iostream>
#include <vector>
#include <algorithm>   // sort, find, max_element, reverse
#include <numeric>     // accumulate

// KEY RULE: pass vectors by (const) reference — passing by value copies the whole vector
void print(const std::vector<int>& v, const std::string& label) {
    std::cout << label << ": [ ";
    for (int x : v) std::cout << x << ' ';
    std::cout << "] size=" << v.size() << " cap=" << v.capacity() << '\n';
}

int main() {
    // ---------- 1. Initialization (most common ways) ----------
    std::vector<int> v1;                       // empty
    std::vector<int> v2(5);                    // {0,0,0,0,0}  size 5
    std::vector<int> v3(5, 7);                 // {7,7,7,7,7}  size 5, value 7
    std::vector<int> v4 = {1, 2, 3, 4};        // initializer list
    std::vector<int> v5(v4);                   // copy
    print(v3, "v3(5,7)");
    print(v4, "v4 list");

    // ---------- 2. size vs capacity, reserve ----------
    // capacity = allocated slots; size = used slots. Vector doubles capacity when full.
    std::vector<int> v;
    v.reserve(10);              // pre-allocate -> avoids repeated reallocation (perf!)
    for (int i = 1; i <= 5; ++i) v.push_back(i * 10);
    print(v, "after push_back");

    // ---------- 3. emplace_back vs push_back ----------
    // emplace_back constructs in-place (no copy/move). For int it's the same,
    // for structs/strings it avoids an extra copy. Prefer emplace_back.
    struct Point { int x, y; Point(int x_, int y_) : x(x_), y(y_) {} };
    std::vector<Point> pts;
    pts.emplace_back(1, 2);     // constructs Point{1,2} directly
    pts.push_back({3, 4});      // creates temp then moves
    std::cout << "pts[0]=(" << pts[0].x << ',' << pts[0].y << ")\n";

    // ---------- 4. Access ----------
    // v[i]      : no bounds check (fast, UB if out of range)
    // v.at(i)   : bounds check, throws std::out_of_range (use in interviews to show safety)
    std::cout << "v[0]=" << v[0] << " v.at(1)=" << v.at(1)
              << " front=" << v.front() << " back=" << v.back() << '\n';

    // ---------- 5. insert / erase (O(n) — shift elements) ----------
    v.insert(v.begin() + 2, 99);            // insert at index 2
    print(v, "insert 99 @2");
    v.erase(v.begin() + 2);                 // erase element at index 2
    v.pop_back();                           // remove last
    print(v, "after erase+pop_back");

    // ---------- 6. erase-remove idiom: remove ALL occurrences of a value ----------
    std::vector<int> vr = {1, 2, 3, 2, 4, 2};
    vr.erase(std::remove(vr.begin(), vr.end(), 2), vr.end());   // C++20: std::erase(vr, 2);
    print(vr, "removed all 2s");

    // ---------- 7. resize vs reserve ----------
    std::vector<int> rz;
    rz.reserve(5);          // capacity 5, size 0  -> v[i] is INVALID yet
    rz.resize(5);           // size 5, elements zero-initialized -> v[i] valid
    rz[4] = 42;             // OK after resize
    print(rz, "resize(5)");

    // ---------- 8. Common algorithms ----------
    std::vector<int> a = {5, 2, 8, 1, 9, 3};
    std::sort(a.begin(), a.end());                          // ascending
    print(a, "sorted");
    std::sort(a.begin(), a.end(), std::greater<int>());     // descending
    print(a, "sorted desc");

    auto it = std::find(a.begin(), a.end(), 8);             // returns iterator or end()
    std::cout << "find 8: " << (it != a.end() ? "found" : "not found") << '\n';
    std::cout << "max=" << *std::max_element(a.begin(), a.end())
              << " min=" << *std::min_element(a.begin(), a.end())
              << " sum=" << std::accumulate(a.begin(), a.end(), 0) << '\n';
    std::reverse(a.begin(), a.end());
    print(a, "reversed");

    // ---------- 9. 2D vector (very common in interviews) ----------
    // rows x cols, all initialized to 0
    int rows = 3, cols = 4;
    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));
    grid[1][2] = 7;
    for (const auto& row : grid) {          // note: const auto& avoids copying each row
        for (int x : row) std::cout << x << ' ';
        std::cout << '\n';
    }

    // ---------- 10. shrink_to_fit / clear / swap ----------
    std::vector<int> big(100);
    big.clear();                            // size=0, capacity unchanged
    std::cout << "after clear: size=" << big.size() << " cap=" << big.capacity() << '\n';
    big.shrink_to_fit();                    // request to release memory (non-binding)
    std::vector<int>().swap(big);           // guaranteed way to free memory

    // ---------- 11. PITFALL: iterator invalidation ----------
    // push_back may reallocate -> ALL iterators/pointers/references become invalid!
    std::vector<int> pit = {1, 2, 3};
    int* p = &pit[0];
    (void)p;                                // keep compiler quiet; p is intentionally dangling
    pit.push_back(4);                       // may reallocate
    // std::cout << *p;  // UB! p may dangle. Re-fetch after modification.

    // ---------- 12. PITFALL: range-for + modify size = UB ----------
    // for (int x : v) v.push_back(x);  // UB — don't modify while range-for iterating

    return 0;
}
