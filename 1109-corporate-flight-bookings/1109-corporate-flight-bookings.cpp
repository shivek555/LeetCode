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
     vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int>res(n+1,0);
        
        for(auto it:bookings){
            res[it[0]-1]+=it[2];
            res[it[1]]-=it[2];
        }
        
        for(int i=1;i<n;i++)
            res[i]+=res[i-1];
            
        res.pop_back();
        return res;
    }
};