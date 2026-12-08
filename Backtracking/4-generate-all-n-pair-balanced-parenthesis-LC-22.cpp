class Solution {
public:
    vector<string> v;
    

    void generate(int co, int cc, string &s, int n )
    {
       if(co==n && cc ==n)
       {
        v.push_back(s);
        return;
       }
       if(co<n)
       {s+="(";
        generate(co+1,cc,s,n);
        s.pop_back();
       }
       if(cc<co)
       {s+=")";
        generate(co,cc+1,s,n);
        s.pop_back();
       }
       return;
    }

    vector<string> generateParenthesis(int n) {
        
        string s;
        generate(0,0,s,n);
        return v;
        
    }
};
