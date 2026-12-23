// 63. Unique Paths II
// https://leetcode.com/problems/unique-paths-ii/

#include <vector>
#include <cstring>
using namespace std;

// intuition 1 (recursive) ->
// To know the number of ways to reach cell (i,j), I need the number of ways to reach
// the cell above it (i-1,j) and the cell to its left (i,j-1), and I add the two.
// If (i,j) is an obstacle, the number of ways to reach it is simply 0.

// intuition 2 (memoization to tabulation) ->
// Converted using the steps in our guide:
// DynamicProgramming/memoization-to-tabulation.html
//
//   1. Loop direction: i needs the smaller i first, and j needs the smaller j first.
//      So i goes from 0 up to n-1, and j goes from 0 up to m-1.
//   2. Which loop is outside: either one works. Cell (i,j) only needs the cell above
//      and the cell to its left. Going row by row, the row above is already complete and
//      the left cell was filled just before. Going column by column, the column on the
//      left is already complete and the cell above was filled just before. Both cells are
//      ready in both orders.
//   3. Base case: if the starting cell in[0][0] is empty, dp[0][0] is 1, otherwise 0.
//   4. Everything else: copy the recursive logic as it is, and replace the recursive calls
//      with dp.

class Solution {
public:
    unsigned int dp[102][102]; // unsigned, because some cells can overflow int:
    // - The final answer fits in int, but we also fill cells that can never reach the end,
    //   and their counts can be huge (up to about 10^58 in a 100x100 grid).
    // - long long holds only about 9*10^18, so it would overflow too.
    // - Overflow in int or long long is undefined behaviour in C++ (LeetCode can give a
    //   runtime error). Unsigned overflow is allowed: the number just wraps around to 0
    //   and continues.
    // - The wrapped values do not spoil the answer: a cell that can reach the end never has
    //   more ways than the answer itself, so every cell the answer uses is small and exact.
    int n,m;


    int numberWays_toReachIJ(int i,int j,vector<vector<int>>& in){
        if(i==-1 || j==-1) return 0;
        if(in[i][j]==1) return 0;
        if(i==0 && j==0) return 1;
        if(dp[i][j]!=-1) return dp[i][j];

        return dp[i][j]=numberWays_toReachIJ(i-1,j,in)+numberWays_toReachIJ(i,j-1,in);

    }
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        n=obstacleGrid.size();
        m=obstacleGrid[0].size();
        memset(dp,-1,sizeof(dp));

        // return numberWays_toReachIJ(n-1,m-1,obstacleGrid);

        dp[0][0]=(obstacleGrid[0][0]+1) % 2; //base case depending on obstacle at starting point

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(i==0 && j==0) continue;
                if(obstacleGrid[i][j]==1) dp[i][j]=0;
                else{
                    dp[i][j]=(i-1>=0?dp[i-1][j]:0)+(j-1>=0?dp[i][j-1]:0);
                }
            }
        }
        return dp[n-1][m-1];
    }
};





// Problem (in short)
// A robot starts at the top-left cell of an n x m grid and wants to reach the
// bottom-right cell. It can only move right or down.
// Cells with 1 are obstacles and cannot be used, cells with 0 are empty.
// Return the number of different paths.

// Constraints
// 1<=n,m<=100
// each cell is 0 or 1
// the answer is at most 2*10^9

// Example
// Input: obstacleGrid = [[0,0,0],[0,1,0],[0,0,0]]
// Output: 2
// (one path goes above the obstacle, the other goes below it)
