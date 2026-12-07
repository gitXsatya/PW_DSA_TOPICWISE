#include <iostream>
#include <vector>
using namespace std;
bool issafe(vector<vector<int>> &grid,int i,int j,int n){
    return i>=0&&j>=0 && i<n&&j<n && grid[i][j]==-1;
}
vector <int> dx{-2,-1,-2,-1,+2,+1,+2,+1};
vector <int> dy{+1,+2,-1,-2,+1,+2,-1,-2};
void display(vector<vector<int>> &grid,int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<grid[i][j]<<"\t";
        }
        cout<<endl;
    }
    cout<<endl;
}
void f(vector<vector<int>> &grid,int i,int j,int n,int count){
    grid[i][j]=count;
    if(count==n*n-1){
        grid[i][j]=count;
        display(grid,n);
        cout<<"*****"<<endl;
        grid[i][j]=-1;
        return;
    }
    //from i,j we can go to 8 positions.
    // for every position we can only go if it is safe.
    for (int k = 0; k < 8;k++)
    {
     if(issafe(grid,i+dx[k],j+dy[k],n)){
        grid[i][j]=count;
        f(grid,i+dx[k],j+dy[k],n,count+1);
    }   
    }
    grid[i][j]=-1;
    
    
}
void knightstour(int i,int j,int n){
    vector<vector<int>> grid(n,vector <int>(n,-1));
    f(grid,i,j,n,0);
}
int main(){
     knightstour(0,0,5);
}