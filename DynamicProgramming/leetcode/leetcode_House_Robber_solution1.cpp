// 198. House Robber
// https://leetcode.com/problems/house-robber/

#include <vector>
#include <cstring>
#include <algorithm>
using namespace std;

// intuition 1 (recursive) ->
// I am standing at house i, and I have either decided to rob it or not to rob it.
// I ask house i+1: "given my decision, what is the maximum amount you can give me
// from your house onwards?"
//
// finding the states -> three things change as we move along the houses:
//   1. i, the house we are standing at
//   2. whether house i is robbed or not
//   3. the amount
// The amount is the answer we are looking for, and it depends on the first two.
// So there are 2 states, (i, robbed or not), and dp stores the maximum amount for each.

class Solution {
public:
    
    
    int dp[103][2];
    int n;

    int findAmount_forHouse_ifCurrentrobbed(int i, bool currRobbed,vector<int>& in){
        if(i==n) return 0;
        if(dp[i][currRobbed]!=-1) return dp[i][currRobbed];
        int answer=0;
        if(currRobbed){
            answer=in[i]+findAmount_forHouse_ifCurrentrobbed(i+1,0,in);
        }
        else{
            answer=max(findAmount_forHouse_ifCurrentrobbed(i+1,0,in),findAmount_forHouse_ifCurrentrobbed(i+1,1,in));
        }
        dp[i][currRobbed]=answer;
        return dp[i][currRobbed];
    }

    int rob(vector<int>& in) {
        memset(dp,-1,sizeof(dp));
        n=in.size();
        return max(findAmount_forHouse_ifCurrentrobbed(0,0,in),findAmount_forHouse_ifCurrentrobbed(0,1,in));
    }
};





// Problem (in short)
// Houses stand in a row, and nums[i] is the money in house i.
// Two neighbouring houses cannot both be robbed.
// Return the maximum amount of money that can be robbed.

// Constraints
// 1<=nums.length<=100
// 0<=nums[i]<=400

// Example
// Input: nums = [2,7,9,3,1]
// Output: 12
// (rob houses 0, 2 and 4: 2+9+1)
