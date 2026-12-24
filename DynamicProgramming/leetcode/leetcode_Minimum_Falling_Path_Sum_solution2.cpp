// 931. Minimum Falling Path Sum
// https://leetcode.com/problems/minimum-falling-path-sum/

#include<bits/stdc++.h>
using namespace std;

// intuition 1 (recursive + memoization) ->
// For any cell (i,j), dp(i,j) tells the minimum sum of a falling path starting from that
// cell.
//
// A mistake I made with memset ->
// I first used an array and tried to fill it with -1e6 using memset, but it got filled
// with a different number. memset does not write the whole number. It keeps only one byte
// of it and copies that byte everywhere. For 0 and -1 every byte is the same, so they work
// correctly. Other numbers may turn into something else (-1e6 becomes -1061109568).
// So I used a vector and filled it with assign.

// intuition 2 (memoization to tabulation) ->
// Converted using the steps in our guide:
// DynamicProgramming/memoization-to-tabulation.html
//
//   1. Loop for i: row i needs row i+1, so the bigger i must be calculated first.
//      So i goes from n down to 0 (n is the base case, so the loop itself starts at n-1).
//   2. Which loop is outside: i always moves in one known direction (to i+1), so it is the
//      outside loop. j moves in both directions (j-1, j and j+1), so it is the inside loop.
//      This way the whole row i+1 is ready before we start row i, and all three cells
//      we need are available.
//   3. Base case: fill dp[n][j] with 0.
//   4. Out of bounds: skip the cell if j<0 or j>=n.

vector<vector<int>> dp(101,vector<int>(101,-1e6));
int n;

class Solution {
public:
    
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int answer=1e6;
        dp.assign(101,vector<int>(101,-1e6));
        n=matrix.size();
        for(int j=0;j<n;j++) dp[n][j]=0;

        for(int i=n-1;i>=0;i--){
            for(int j=0;j<n;j++){
                int answer=1e6;
                answer=min(answer,dp[i+1][j]);
                if(j+1<n) answer=min(answer,dp[i+1][j+1]);
                if(j-1>=0) answer=min(answer,dp[i+1][j-1]);
                dp[i][j]=answer+matrix[i][j];
            }
        }
        for(int j=0;j<n;j++) answer=min(answer,dp[0][j]);
        
        return answer;
    }
};





// Problem (in short)
// Given an n x n matrix of numbers, start at any cell in the first row and fall to the
// last row. From (i,j) you can go to the row below, either straight down or one step
// diagonally left or right: (i+1,j-1), (i+1,j) or (i+1,j+1).
// Return the smallest possible sum of the cells on the path.

// Constraints
// 1<=n<=100
// -100<=matrix[i][j]<=100

// Example
// Input: matrix = [[2,1,3],[6,5,4],[7,8,9]]
// Output: 13
// (1+5+7, or 1+4+8)
