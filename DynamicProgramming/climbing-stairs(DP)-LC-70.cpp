class Solution {
public:
    int climbStairs(int n) {
        
        vector<int> dp(3);
        dp[1]=1;
        dp[2]=2;
        for(int i=3;i<=n;++i)
        {
            dp[i%3] = dp[(i-1)%3] + dp[(i-2)%3];
        }
        return dp[n%3];

        
    }
};

//recursive approach TLE

/*
class Solution {
public:
    int solve(int i, int n)
    {
        if(i==n){return 1;}
        if(i>n){return 0;}
        
        int a = solve(i+1,n);
        int b = solve(i+2,n);

        return a+b;
    }
    int climbStairs(int n) {
        
        return solve(0,n);

        
    }
};

*/
