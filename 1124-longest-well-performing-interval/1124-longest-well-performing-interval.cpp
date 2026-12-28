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
int longestWPI(vector<int>& hours) {
    int n = hours.size();
    vector<int> ps(n + 1, 0);

    for (int i = 0; i < n; ++i) {
        ps[i + 1] = ps[i] + (hours[i] > 8 ? 1 : -1);
    }

    int lo = 1, hi = n, ans = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        bool found = false;
        int min_prefix = INT_MAX;

        for (int i = mid; i <= n; ++i) {
            min_prefix = min(min_prefix, ps[i - mid]);
            if (ps[i] - min_prefix > 0) {
                found = true;
                break;
            }
        }

        if (found) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}
};