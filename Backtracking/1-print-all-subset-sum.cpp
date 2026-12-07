#include <bits/stdc++.h>
void SubsetSum(int i, int s, vector<int> v, int N)
{
  if(i==N)
  {
    cout<<s<<"\n";
    return;
  }

  SubsetSum(i+1,s+v[i],v,N);
  SubsetSum(i+1,s,v,N);
  return;
}

void printAll(vector<int> v, int N)
{
  SubsetSum(0, 0, v, N);
}
// TC : 2^N
