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
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
         vector<int>ans;
        vector<bool>currentBulbStatus(101,false);
        for(int i=0;i<bulbs.size();i++){
            int currentBulbToBeToggeled=bulbs[i];
            currentBulbStatus[currentBulbToBeToggeled]
                          =!currentBulbStatus[currentBulbToBeToggeled];
        }
        for(int i=1;i<=100;i++){
            if(currentBulbStatus[i]==true)ans.push_back(i);
        }
        return ans;
    }
};