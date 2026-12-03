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
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        vector<pair<int,int>>v;
        for(int i =0;i<trips.size();i++){
            v.push_back({trips[i][1],trips[i][0] });
            
            v.push_back({trips[i][2],-trips[i][0] });
        }
        sort(v.begin(),v.end());
        int filled=0;
        for(int i =0;i<v.size();i++){
            filled+=v[i].second;
            if(filled>capacity) return false;
        }
        return true;
    }
};