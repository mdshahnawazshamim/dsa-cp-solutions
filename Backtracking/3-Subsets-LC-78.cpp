class Solution {
public:
 vector<vector<int>> last_ans;

 void allSubset(vector<int> &nums,int i,vector<int> &ans,int N)
 {
    if(i==N)
    {
        last_ans.push_back(ans);
        return;
    }
    ans.push_back(nums[i]);
    allSubset(nums,i+1,ans,N);
    ans.pop_back();
    allSubset(nums,i+1,ans,N);
 }
    
    vector<vector<int>> subsets(vector<int>& nums) {
        int N = nums.size();
        vector<int> ans;

        allSubset(nums,0,ans,N);
        return last_ans;

        
    }
};
//TC: (2^N) * N
