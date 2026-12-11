//When we decide NOT to take an element, skip all its consecutive duplicates.
class Solution {
public:
    vector<vector<int>> ans;

    void solve(int i, vector<int>& nums, vector<int>& v, int n)
    {
        if(i==n)
        {
            ans.push_back(v);
            return;
        }

        v.push_back(nums[i]);
        solve(i+1,nums,v,n);
        v.pop_back();

        int j = i+1;

        while(j<n && nums[j]==nums[j-1])
        {
            j++;
        }

        solve(j,nums,v,n);
        return;
    }
    
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        
        int n = nums.size();
        sort(nums.begin(),nums.end());
        vector<int> v;

        solve(0,nums,v,n);
        return ans;
        
    }
};
