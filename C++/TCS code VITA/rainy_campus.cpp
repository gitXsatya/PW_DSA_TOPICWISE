#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
ios::sync_with_stdio(false);
cin.tie(nullptr);

int N,P,M;
cin>>N>>P>>M;

vector<vector<int>> loc(P,vector<int>(M));
for(int p=0;p<P;p++)
for(int t=0;t<M;t++)
cin>>loc[p][t];

vector<vector<int>> movesout(M-1,vector<int>(N,0));
vector<vector<int>> movesin(M-1,vector<int>(N,0));

for(int p=0;p<P;p++){
    int prev=-1;
    for(int t=0;t<M;t++){
        if(loc[p][t]==0) continue;

        if(prev!=-1 && prev!=loc[p][t]){
            movesout[t-1][prev-1]++;
            movesin[t-1][loc[p][t]-1]++;
        }
        prev=loc[p][t];
    }
}

vector<long long> comeout(N,0),comein(N,0),need(N,0);

for(int t=0;t<M-1;t++){
    for(int b=0;b<N;b++)
        comeout[b]+=movesout[t][b];

    for(int b=0;b<N;b++){
        need[b]=max(need[b],comeout[b]-comein[b]);
    }

    for(int b=0;b<N;b++)
        comein[b]+=movesin[t][b];
}

long long total=0;
for(int b=0;b<N;b++) total+=need[b];

cout<<total<<"\n";
return 0;
}