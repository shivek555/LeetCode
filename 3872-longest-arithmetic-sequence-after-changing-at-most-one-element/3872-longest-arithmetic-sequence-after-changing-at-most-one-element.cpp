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
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size(), ans = 0, clean = 0, before = 0, fresh = 0, old = 0;
        double pp = NAN, p = NAN;   
        for (int i = 1; i < n; i++) {
            double d = nums[i] - nums[i - 1];
            old = max(
                d == p ? old + 1 : 0,   
                2 * d == pp + p ? fresh + 1 : 0   );
            fresh = 2 + (2 * pp == p + d ? before : 0);  
            before = exchange(clean, d == p ? clean + 1 : 1);
            ans = max({ans, clean + 1, fresh, old});  
            pp = exchange(p, d);
        }

        return min(ans, n - 1) + 1;
    }
};