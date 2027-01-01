/*
Majority Element-I
Given an integer array nums of size n, return the majority element of the array.

The majority element of an array is an element that appears more than n/2 times in the array. The array is guaranteed to have a majority element.
Example 1:

Input: nums = [7, 0, 0, 1, 7, 7, 2, 7, 7]

Output: 7

Explanation:

The number 7 appears 5 times in the 9 sized array
Example 2:

Input: nums = [1, 1, 1, 2, 1, 2]

Output: 1

Explanation:

The number 1 appears 4 times in the 6 sized array
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int element = nums[0], count = 1, n = nums.size();
        for(int i=1; i<n; i++){
            if(nums[i] == element) count+=1;
            else{
                count-=1;
                if(count == 0) count = 1, element=nums[i];
            }
        }
        return element;
    }
};

int main(){
    Solution sol = Solution();
    vector<int> nums = {-1, -1, -1, -1};
    int ans = sol.majorityElement(nums);
    cout<<"Printing the majority element here "<<ans<<endl;
}