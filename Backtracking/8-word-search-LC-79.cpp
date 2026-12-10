class Solution {
public:
    
    bool check(vector<vector<char>>& board, int n, int m, int r, int c, string &word, int l, int i )
    {
        if(i==l){return true;}
        if(r<0 || r>=m || c<0 || c>=n || board[r][c] != word[i]){return false;}

        board[r][c]='#';

        bool c1 = check(board,n,m,r-1,c,word,l,i+1);
        bool c2 = check(board,n,m,r,c+1,word,l,i+1);
        bool c3 = check(board,n,m,r+1,c,word,l,i+1);
        bool c4 = check(board,n,m,r,c-1,word,l,i+1);

        board[r][c]=word[i];
        return c1 || c2 || c3 || c4;
    }
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        int l = word.size();

        for(int i=0;i<m;++i)
        {
            for(int j=0;j<n;++j)
            {
                if(check(board,n,m,i,j,word,l,0))
                {
                    return true;
                }
            }
        }
        return false;
        }
    

        
    };
