// 63. Unique Paths II
// https://leetcode.com/problems/unique-paths-ii/

#include <vector>
#include <cstring>
using namespace std;

// intuition 1 (recursive) ->
// To know the number of ways to reach cell (i,j), I need the number of ways to reach
// the cell above it (i-1,j) and the cell to its left (i,j-1), and I add the two.
// If (i,j) is an obstacle, the number of ways to reach it is simply 0.

class Solution {
public:
    int dp[102][102];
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

        return numberWays_toReachIJ(n-1,m-1,obstacleGrid);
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
