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
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        stack<int> highs, lows;
        long long ans = 0;

        for (int r = 0; r <= n; ++r) {
            while (!highs.empty() && (r == n || nums[highs.top()] <= nums[r])) {
                int i = highs.top();
                highs.pop();
                int left = highs.empty() ? -1 : highs.top();
                ans += 1LL * nums[i] * (i - left) * (r - i);
            }

            while (!lows.empty() && (r == n || nums[lows.top()] >= nums[r])) {
                int i = lows.top();
                lows.pop();
                int left = lows.empty() ? -1 : lows.top();
                ans -= 1LL * nums[i] * (i - left) * (r - i);
            }

            if (r < n) {
                highs.push(r);
                lows.push(r);
            }
        }
        return ans;
    }
};