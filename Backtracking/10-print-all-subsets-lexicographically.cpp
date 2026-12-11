
void solve(vector<int> &arr, int N, vector<int> &v, int i )
{
  for(int k=0;k<v.size();++k)
    {
      cout<<v[k]<<" ";
    }
  cout<<"\n";

  for(int j=i;j<N;++j)
    {
      v.push_back(arr[j]);
      solve(arr,N,v,j+1);
      v.pop_back();
    }
  return;
}
void printSub(vector<int> &arr)
{
  int N = arr.size();
  vector<int> v;
  sort(arr.begin(),arr.end());

  solve(arr,N,v,0);
}
