class Solution {
  public:
    vector<string> ans;

    bool solve(vector<vector<int>>& maze, int r, int c, int i, int j, string &s)
    {
        if(i<0 || i>=r || j<0 || j>=c || maze[i][j]==0)
        {
            return 0;
        }
        if(i==r-1 && j==c-1)
        {   ans.push_back(s);
            return 1;
        }
        maze[i][j] = 0;

        s.push_back('D');
        solve(maze,r,c,i+1,j,s);
        s.pop_back();
        
        s.push_back('L');
        solve(maze,r,c,i,j-1,s);
        s.pop_back();

        s.push_back('R');
        solve(maze,r,c,i,j+1,s);
        s.pop_back();
        
        s.push_back('U');
        solve(maze,r,c,i-1,j,s);
        s.pop_back();
        
        maze[i][j] = 1;

        return 0;

    }
    vector<string> ratInMaze(vector<vector<int>>& maze) {

        string s = "";
        int rows = maze.size();
        int cols = maze[0].size();
        solve(maze,rows,cols,0,0,s);
        return ans;

    }
};

// TC: 4^(rows * cols)
