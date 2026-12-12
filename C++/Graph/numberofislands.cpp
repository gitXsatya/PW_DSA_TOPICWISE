#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        int cc=0;
        for(int r=0;r<rows;r++){
            for(int c=0;c<cols;c++){
                if(grid[r][c]=='0')continue;
                cc++;
                grid[r][c]='0';
                queue <pair<int,int>> q;
                q.push({r,c});
                while(!q.empty()){
                    auto curr = q.front();
                    q.pop();
                    int currrow = curr.first;
                    int currcol = curr.second;
                    if(currrow-1>=0&&grid[currrow-1][currcol]=='1'){
                        q.push({currrow-1,currcol});
                        grid[currrow-1][currcol]='0';
                    }
                    if(currrow+1<rows&&grid[currrow+1][currcol]=='1'){
                        q.push({currrow+1,currcol});
                        grid[currrow+1][currcol]='0';
                    }
                    if(currcol-1>=0&&grid[currrow][currcol-1]=='1'){
                        q.push({currrow,currcol-1});
                        grid[currrow][currcol-1]='0';
                    }
                    if(currcol+1<cols&&grid[currrow][currcol+1]=='1'){
                        q.push({currrow,currcol+1});
                        grid[currrow][currcol+1]='0';
                    }
                }
            }
        }
        return cc;
    }
};
int main(){
    int rows,cols;
    cin>>rows>>cols;
    vector <vector<char>> grid(rows,vector<char>(cols));
    for(int r=0;r<rows;r++){
        for(int c=0;c<cols;c++){
            cin>>grid[r][c];
        }
    }
    Solution s;
    cout<<s.numIslands(grid)<<"\n";
    return 0;
}



