/*
Majority Element-II

Given an integer array nums of size n. Return all elements which appear more than n/3 times in the array. The output can be returned in any order.
Example 1:

Input: nums = [1, 2, 1, 1, 3, 2]

Output: [1]

Explanation:

Here, n / 3 = 6 / 3 = 2.

Therefore the elements appearing 3 or more times is : [1]
Example 2:

Input: nums = [1, 2, 1, 1, 3, 2, 2]

Output: [1, 2]

Explanation:

Here, n / 3 = 7 / 3 = 2.

Therefore the elements appearing 3 or more times is : [1, 2]
*/

#include<bits/stdc++.h>
using namespace std;


class Solution {
public:
    vector<int> majorityElementTwo(vector<int>& nums) {
        int count1 = 0, element1 = 0, count2 = 0, element2 = 0, n = nums.size();
        for(auto x: nums){
            if(count1 > 0 && element1 == x) count1+=1;
            else if(count2 > 0 && element2 == x) count2+=1;
            else if(count1 == 0) element1 = x, count1=1;
            else if(count2 == 0) element2 = x, count2=1;
            else count1-=1, count2-=1;
        }
        count1 = 0;
        count2 = 0;
        for (int x : nums) {
            if (x == element1) count1++;
            else if (x == element2) count2++;
        }

        vector<int> ans;
        if (count1 > n / 3) ans.push_back(element1);
        if (count2 > n / 3) ans.push_back(element2);
        return ans;
    }
};


int main(){
    Solution sol = Solution();
    vector<int> nums = {-1, -1, -1, -1};
    vector<int> ans = sol.majorityElementTwo(nums);
    cout<<"Printing the majority elements here ";
    for(auto ele: ans) cout<<ele<<" ";
    cout<<endl;
}