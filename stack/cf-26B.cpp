#include <bits/stdc++.h>
using namespace std;

int main() {
	string s;cin>>s;
	int n = s.size();
	stack<char> st;
	int ans = 0;

	
	for(int i=0;i<n;++i)
	{
	    if(s[i]=='(')
	    {
	        st.push(s[i]);
	    }
	    else
	    {
	        if(st.size()!=0 && st.top()=='(')
	        {
	            st.pop();
	            ans+=2;
	        }
	        else
	        {
	            st.push(s[i]);
	        }
	    }
	}
	cout<<ans;

}
