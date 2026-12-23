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

// intuition 2 (memoization to tabulation) ->
// Same idea as intuition 1, converted using the steps in our guide:
// DynamicProgramming/memoization-to-tabulation.html
//
//   1. States: the changing states are i and currRobbed, so the table is dp[i][currRobbed].
//   2. Loop for i: house i needs the answer of house i+1, so bigger i must be calculated
//      before smaller i. So i goes from n down to 0 (n is the base case, so the loop
//      itself starts at n-1).
//   3. Loop for currRobbed: it has only 2 values (0 and 1), so no loop is needed,
//      we just fill both.
//   4. Base case: the recursion returns 0 when i==n, so dp[n] is filled with 0.
//   5. Everything else: copy the recursive logic exactly, and replace each function call
//      with dp.

class Solution {
public:
    
    
    int dp[103][2];
    int n;
    
    int rob(vector<int>& in) {
        memset(dp,-1,sizeof(dp));
        n=in.size();
        dp[n][0]=0;dp[n][1]=0;
        for(int i=n-1;i>=0;i--){
            int answer=0;
            dp[i][1]=in[i]+dp[i+1][0];
            dp[i][0]=max(dp[i+1][0],dp[i+1][1]);
        }
        return max(dp[0][0],dp[0][1]);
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
