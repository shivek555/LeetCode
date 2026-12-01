#pragma GCC optimize("Ofast")

#include <bits/stdc++.h>
using namespace std;

static constexpr size_t max_align = alignof(max_align_t);
alignas(max_align) static unsigned char BUFFER[64 * 1024 * 1024];
static size_t pos = 0;

void *operator new(const size_t size) {
    const size_t padding = (max_align - (pos % max_align)) % max_align;
    pos += padding + size;
    return static_cast<void *>(&BUFFER[pos - size]);
}

void *operator new[](const size_t size) { return operator new(size); }
void operator delete(void *) noexcept {}
void operator delete[](void *) noexcept {}
void operator delete(void *, size_t) noexcept {}
void operator delete[](void *, size_t) noexcept {}

class Solution {
public:
    Solution() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
        cout.tie(nullptr);
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        long long lab = lcm((long long)a, (long long)b);
        long long lac = lcm((long long)a, (long long)c);
        long long lbc = lcm((long long)b, (long long)c);
        long long labc = lcm(lab, (long long)c);

        auto countUgly = [&](long long x) -> long long {
            return x / a + x / b + x / c - x / lab - x / lac - x / lbc +
                   x / labc;
        };

        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (countUgly(mid) >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return (int)lo;
    }
};