#include <iostream>
#include <vector>
#include <cstring>
#include <climits>
using namespace std;
int grid[6][6] = {
    {0, 14, 4, 10, 20, 7},
    {14, 0, 7, 8, 7, 9},
    {4, 7, 0, 7, 16, 5},
    {10, 8, 7, 0, 9, 6},
    {20, 7, 16, 9, 0, 12},
    {7, 9, 5, 6, 12, 0}
}; 
int dp[10][1<<10];
int tsp(int curr,int mask,int n){
    if(mask==(1<<n)-1){
        return grid[curr][0]; 
    }
    if(dp[curr][mask]!=-1)return dp[curr][mask];
    int ans = INT_MAX;
    for(int neigh=0;neigh<n;neigh++){
        if((mask&(1<<neigh))==0){
            ans=min(ans,grid[curr][neigh]+tsp(neigh,mask |(1<<neigh),n));
        }
    }
    return dp[curr][mask]=ans;

}
int main(){
    memset(dp,-1,sizeof(dp));
    cout<<tsp(0,1,6);
    return 0;
}