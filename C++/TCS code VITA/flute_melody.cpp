#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){


// formatted indentation using preetier  // 


    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,H,B;
    cin>>n>>H>>B;
    vector<int> W(H);
    for(int j=0;j<H;j++) cin>>W[j];

    int total = 1<<H;
    vector<int> cost(total,0);

    for(int x=0;x<total;x++)
        for(int j=0;j<H;j++)
            if(x>>j&1) cost[x]+=W[j];

    const int INF = 1e9;
    int sz = total*(B+1);

    vector<int> dp(sz,INF);
    dp[B]=0;

    for(int i=0;i<n;i++){
        char type;
        cin>>type;

        vector<int> ndp(sz,INF);

        if(type=='N'){
            int k;
            cin>>k;

            vector<int> masks(k),need(k);
            for(int t=0;t<k;t++) cin>>masks[t]>>need[t];

            for(int mask=0;mask<total;mask++)
            for(int b=0;b<=B;b++){
                int id = mask*(B+1)+b;
                if(dp[id]>=INF) continue;

                for(int t=0;t<k;t++){
                    if(b<need[t]) continue;

                    int cur = dp[id]+cost[mask^masks[t]];
                    int nid = masks[t]*(B+1)+(b-need[t]);

                    ndp[nid] = min(ndp[nid],cur);
                }
            }
        }
        else {
            int x;
            cin>>x;

            for(int mask=0;mask<total;mask++)
                       for(int b=0;b<=B;b++){
                int id = mask*(B+1)+b;
                if(dp[id]>=INF) continue;

                int nb = min(b+x,B);
                int nid = mask*(B+1)+nb;

                ndp[nid] = min(ndp[nid],dp[id]);
            }
        }

        dp.swap(ndp);
    }

    int answer = INF;
    for(int v:dp)
        answer=min(answer,v);

    cout<<(answer>=INF?-1:answer)<<"\n";
    return 0;
}