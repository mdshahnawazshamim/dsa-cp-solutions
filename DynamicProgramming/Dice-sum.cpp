//Q. Number of ways to reach sum == N, while throwing dice as much times as you need?

int ways(int i, int N, vector<int> &dp)
{
  if(i==N){return 1;}
  if(i>N){return 0;}

  if(dp[i]==-1)
  {
    int ans=0;
    for(int j=1;j<=6;++j)
    {
      ans+=ways(i+j,N,dp);
    }
    dp[i]=ans;
  }

  return dp[i];
}

int main()
{ 
  int N;cin>>N;
  vector<int> dp(N+1, -1);
  return ways(0,N,dp);
}
