#include <iostream>
#include <vector>
#include <list>
#include <unordered_set>
using namespace std;
int v;
vector <vector<int>> result;
unordered_set <int> visited;
vector <list<int>> graph;
void add_edge(int src,int dest,bool bi_dir=true){
    graph[src].push_back(dest);
    if(bi_dir){
        graph[dest].push_back(src);
    }
}
void dfs(int curr,int end,vector <int> &path){
    if(curr==end){
        path.push_back(curr);
        result.push_back(path);
        path.pop_back();
        return;
    }
    visited.insert(curr);
    path.push_back(curr);
    for (auto neighbour : graph[curr]){
        if(!visited.count(neighbour)){
            dfs(neighbour,end,path);
        }
    }
    path.pop_back();
    visited.erase(curr);
    return ;
}
void allpath(int src,int dest){
    vector <int> v;
    visited.clear();
    result.clear();
    dfs(src,dest,v);
   
}

int main(){
    cin>>v;
    graph.resize(v,list<int>());
    visited.clear();
    int e;
    cin>>e;
    while(e--){
        int s,d;
        cin>>s>>d;
        add_edge(s,d);
    }
    int x,y;
    cin>>x>>y;
    allpath(x,y);
    for(auto path : result){
        for(auto ele : path){
            cout<<ele<<" ";
        }
        cout<<endl;
    }
}