class Solution {
  public:
  
    int solve(int i, int j, vector<int>& arr,vector<vector<int>> &dp )
    {
        if(i==-1)
        {
            return j==0;
        }
        if(dp[i][j]==-1)
        {
            bool a = solve(i-1,j,arr,dp);
            bool b = false;
            if(arr[i]<=j)
            {
               b= solve(i-1,j-arr[i],arr,dp);
            }
            dp[i][j]= a || b;
        }
        return dp[i][j];
    }
    bool isSubsetSum(vector<int>& arr, int sum) {
        // code here
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(sum + 1, -1));
        
        return solve(n-1,sum,arr,dp);
    }
};
