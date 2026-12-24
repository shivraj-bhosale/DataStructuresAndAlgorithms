// 115. Distinct Subsequences
// https://leetcode.com/problems/distinct-subsequences/

#include <string>
#include <cstring>
using namespace std;

// n is the size of string 1 (s), m is the size of string 2 (t).

// intuition 1 (brute force) ->
// Form every subsequence of size m from string 1 and compare each one with string 2.

// intuition 2 (recursive + memoization) ->
// i is a character of string 1 and j is a character of string 2.
// At any (i,j), recursively calculate: in how many ways can string 2 from j till its end
// be matched using string 1 from i till its end?
// The same (i,j) comes up again and again, so store its answer in dp and reuse it.
//
// The most important part is one condition: when to add 1 to the answer.
// We add 1 only when s[i] matches the last character of string 2 (j==m-1), because
// that is when one full match is completed.

class Solution {

int dp[1001][1001];
int n,m;
public:
    int numberOfWays_stringMatches_afterIJ(int i, int j, string &s, string &t){
        if(i==n || j==m) return 0;
        if(dp[i][j]!=-1) return dp[i][j];
        int answer=0;
        if(j==m-1 && s[i]==t[j]) answer=1;
        if(s[i]==t[j]){
            answer+=numberOfWays_stringMatches_afterIJ(i+1,j+1,s,t);
        }
        answer+=numberOfWays_stringMatches_afterIJ(i+1,j,s,t);
        return dp[i][j]=answer;
    }

    int numDistinct(string s, string t) {   
        n=s.size();
        m=t.size();
        memset(dp,-1,sizeof(dp));
        return numberOfWays_stringMatches_afterIJ(0,0,s,t);
    }
};





// Problem (in short)
// Given two strings s and t, count the different ways to delete some (or no) characters
// from s, keeping the order of the rest, so that what remains is equal to t.

// Constraints
// 1<=s.length,t.length<=1000
// s and t have only English letters
// the answer fits in a 32-bit signed integer

// Example
// Input: s = "rabbbit", t = "rabbit"
// Output: 3
// (s has three b's and t needs two, so there are 3 ways to choose which b to drop)
