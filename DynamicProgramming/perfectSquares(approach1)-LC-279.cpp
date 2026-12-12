class Solution {
public:
    int solve(int i, int n, vector<int> &dp)
    {   if(i==n){return 0;}

        if(dp[i]==-1)
        {
            int ans = INT_MAX;
            for(int j=1;i+(j*j)<=n;++j)
            {
               ans = min(ans,solve(i+(j*j), n, dp));
            }
            dp[i] = ans+1;
        }
        return dp[i];

    }
    int numSquares(int n) {
        vector<int> dp(n+1,-1);

        return solve(0,n,dp);
    }
};
