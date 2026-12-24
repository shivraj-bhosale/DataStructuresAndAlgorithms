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

// intuition 3 (memoization to tabulation) ->
// Converted using the steps in our guide:
// DynamicProgramming/memoization-to-tabulation.html
//
// In the recursion both i and j increase, so the bigger values are needed first.
// So both loops go from the end down to the start (i from n-1 to 0, j from m-1 to 0).
// Row n and column m are the base cases, and they are filled with 0 before the loops.
//
// Why dp is unsigned int: the final answer fits in int, but tabulation also fills cells
// the recursion never visits, and their counts can overflow int. Unsigned numbers wrap
// around safely, and the answer never uses those cells' wrapped values.

class Solution {

unsigned int dp[1001][1001];
int n,m;
public:
    int numDistinct(string s, string t) {   
        n=s.size();
        m=t.size();
        memset(dp,-1,sizeof(dp));
        for(int i=0;i<=n;i++) dp[i][m]=0;
        for(int j=0;j<=m;j++) dp[n][j]=0;

        for(int i=n-1;i>=0;i--){
            for(int j=m-1;j>=0;j--){
                int answer=0;
                if(j==m-1 && s[i]==t[j]) answer=1;
                if(s[i]==t[j]){
                    answer+=dp[i+1][j+1];
                }
                answer+=dp[i+1][j];
                dp[i][j]=answer;
            }
        }
        return dp[0][0];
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
