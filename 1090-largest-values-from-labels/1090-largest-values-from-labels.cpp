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
    int largestValsFromLabels(vector<int>& values, vector<int>& labels, int numWanted, int useLimit) {
        const int n = values.size();
        vector<uint32_t> items(n);
        for(int i=0;i<n;++i){
            items[i] = (static_cast<uint32_t>(values[i]) << 16) | static_cast<uint32_t>(labels[i]);
        }
        sort(items.begin(),items.end(),greater<uint32_t>());
        uint16_t cnt[20001] = {0};
        int ans = 0;
        
        for (int i = 0; i < n && numWanted > 0; ++i) {
            int val = items[i] >> 16;
            int lbl = items[i] & 0xFFFF;
            
            if (cnt[lbl] < useLimit) {
                ++cnt[lbl];
                ans += val;
                --numWanted;
            }
        }
        
        return ans;
    }
};