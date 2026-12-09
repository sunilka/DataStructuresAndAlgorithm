/*
2301. Match Substring After Replacement

You are given two strings s and sub. You are also given a 2D character array mappings where mappings[i] = [oldi, newi] indicates that you may perform the following operation any number of times:

Replace a character oldi of sub with newi.
Each character in sub cannot be replaced more than once.

Return true if it is possible to make sub a substring of s by replacing zero or more characters according to mappings. Otherwise, return false.

A substring is a contiguous non-empty sequence of characters within a string.

Example 1:

Input: s = "fool3e7bar", sub = "leet", mappings = [["e","3"],["t","7"],["t","8"]]
Output: true
Explanation: Replace the first 'e' in sub with '3' and 't' in sub with '7'.
Now sub = "l3e7" is a substring of s, so we return true.
Example 2:

Input: s = "fooleetbar", sub = "f00l", mappings = [["o","0"]]
Output: false
Explanation: The string "f00l" is not a substring of s and no replacements can be made.
Note that we cannot replace '0' with 'o'.
Example 3:

Input: s = "Fool33tbaR", sub = "leetd", mappings = [["e","3"],["t","7"],["t","8"],["d","b"],["p","b"]]
Output: true
Explanation: Replace the first and second 'e' in sub with '3' and 'd' in sub with 'b'.
Now sub = "l33tb" is a substring of s, so we return true.

 

Constraints:

1 <= sub.length <= s.length <= 5000
0 <= mappings.length <= 1000
mappings[i].length == 2
oldi != newi
s and sub consist of uppercase and lowercase English letters and digits.
oldi and newi are either uppercase or lowercase English letters or digits.
*/

#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool calc(string &s, string &sub, unordered_map<char, vector<char>> &m, int idx){
        if(idx >= sub.size()){
            if(s.find(sub) != string::npos){
                return true;
            }
            return false;
        }
        bool with_replacement = false, without_replacement = false;
        // Without replacement
        without_replacement = calc(s, sub, m, idx+1);
        if(without_replacement) return true;

        // With replacement
        vector<char> mapped_chars;
        if(m.count(sub[idx])) mapped_chars = m[sub[idx]];
        for(int i=0; i<mapped_chars.size(); i++){
            char old_char = sub[idx];
            sub[idx] = mapped_chars[i];
            with_replacement = calc(s, sub, m, idx+1);
            if(with_replacement) break;
            sub[idx] = old_char;
        }
        return without_replacement || with_replacement;
    }
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, vector<char>> m;
        for(int i=0; i<mappings.size(); i++) m[mappings[i][0]].push_back(mappings[i][1]);
        return calc(s, sub, m, 0);
    }
};

/*
Time complexity: 
Let N be the size of s and S is the size of sub and K be the maximum replacements available for a single character.
Here we see that there are 2 states in the DP, namely: (sub, idx). And idx can take upto K+1 valeus and sub can go upto 
(K+1)^S. Hence this gives (K+1)^S*S states.

Per state:
Comparing the 2 strings would take S and tree would ahve the height log(K+1)^S which gives O(S*log(K+1)^S).

Total time complexity: O((K+1)^S * S * (N+S+log((K+1^S))))

Space complexity: O((K+1)^S.S+M)
*/



class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, unordered_set<char>> m;
        for(auto info: mappings) m[info[0]].insert(info[1]);
        int i=0, j=0;
        while(i<s.size()){
            if(s[i] == sub[j] || m[sub[j]].count(s[i])){
                int tempi = i;
                tempi++, j++;
                while(tempi<s.size() && j<sub.size()){
                    if(s[tempi] == sub[j] || m[sub[j]].count(s[tempi])) tempi++, j++;
                    else break;
                }
                if(j>=sub.size()) return true;
            }
            i+=1, j=0;
        }
        return false;
    }
};


/*
Time complexity: O(N*S), where N is the length of the given string s and S is the length of the given string sub.
Space complexity: O(M), where M is the length of the mappings.
*/