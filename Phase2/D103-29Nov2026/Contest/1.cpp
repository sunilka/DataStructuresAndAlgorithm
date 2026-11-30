#include <bits/stdc++.h>
using namespace std;

int n;
long long gap, boost;
vector<int> pos, rev;
vector<vector<long long>> memo;

// Smallest index j > i with pos[j] >= pos[i] + dist
int nextIdx(int i, long long dist) {
    long long target = (long long)pos[i] + dist;
    auto it = lower_bound(pos.begin() + i + 1, pos.end(), target);
    return int(it - pos.begin());
}

long long dfs(int i, int usedBoost) {
    if (i >= n) return 0;

    long long& res = memo[i][usedBoost];
    if (res != -1) return res;

    // Choice 1: Do not place a billboard at position i
    long long best = dfs(i + 1, usedBoost);

    if (usedBoost == 0) {
        // Choice 2a: Place a normal billboard -> next position at least pos[i] + gap
        long long normalVal = (long long)rev[i] + dfs(nextIdx(i, gap), 0);

        // Choice 2b: Place a boost billboard -> next position at least pos[i] + 2 * gap
        long long boostVal = boost * (long long)rev[i] + dfs(nextIdx(i, 2 * gap), 1);

        best = max({best, normalVal, boostVal});
    } else {
        // Choice 3: Boost already used -> only normal billboard, next at least pos[i] + gap
        long long normalVal = (long long)rev[i] + dfs(nextIdx(i, gap), 1);
        best = max(best, normalVal);
    }

    return res = best;
}

long long maxRevenue(vector<int>& positions, vector<int>& revenue, int g, int b) {
    n = (int)positions.size();
    gap = g;
    boost = b;
    pos = positions;
    rev = revenue;

    memo.assign(n, vector<long long>(2, -1));
    return dfs(0, 0);
}


int main(){
    vector<int> positions = {1,5,9};
    vector<int> revenue = {2,3,4};
    int gap = 4, boost = 2;
    cout<<"Printing the answer here "<<maxRevenue(positions, revenue, gap, boost);
   
}