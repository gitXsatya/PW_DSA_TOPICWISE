#include <bits/stdc++.h>
using namespace std;
vector <int> segTree;
vector <int> lazy;
void build_tree(int arr[],int i,int low ,int high){
    if(low==high){
        segTree[i]=arr[low];
        return;
    }
    int mid = low+(high-low)/2;
    build_tree(arr,2*i+1,low,mid); //lst
    build_tree(arr,2*i+2,mid+1,high); //rst
    segTree[i]=(segTree[2*i+1]+segTree[2*i+2]);
}
int get_sum(int i,int low,int high,int l,int r){
    if(lazy[i]!=0){
        int ranges = high-low+1;
        segTree[i]+=ranges*lazy[i];
        if(low!=high){
            lazy[2*i+1]+=lazy[i];
            lazy[2*i+2]+=lazy[i];
        }
        lazy[i]=0;
    }
    if(r<low||l>high) return 0;
    if(low>=l&&high<=r){
        return segTree[i];  
    }
    int mid = low+(high-low)/2;
    int leftsum=get_sum(2*i+1,low,mid,l,r);
    int rightsum=get_sum(2*i+2,mid+1,high,l,r);
    return leftsum+rightsum;

}
void updateRange(int i,int low,int high,int l,int r,int val){
    if(lazy[i]!=0){
        int ranges = high-low+1;
        segTree[i]+=ranges*lazy[i];
        if(low!=high){
            lazy[2*i+1]+=lazy[i];
            lazy[2*i+2]+=lazy[i];
        }
        lazy[i]=0;
    }
    if(r<low||l>high) return ;
    if(low>=l&&high<=r){
       int ranges = high-low+1;
       segTree[i]+=ranges*val;
       if(low!=high){
            lazy[2*i+1]+=val;
            lazy[2*i+2]+=val;
        }
        return;
    }
    int mid = low+(high-low)/2;
    updateRange(2*i+1,low,mid,l,r,val);
    updateRange(2*i+2,mid+1,high,l,r,val);
     segTree[i]=(segTree[2*i+1]+segTree[2*i+2]);
    

}
int main(){
    int arr[]={1,4,2,8,6,4,9,3};
    int n =  sizeof(arr)/4;
    segTree.resize(4*n);
    lazy.resize(4*n,0);
    build_tree(arr,0,0,n-1);
    cout<<get_sum(0,0,n-1,1,3)<<endl;
    updateRange(0,0,n-1,2,5,10);
    cout<<get_sum(0,0,n-1,1,3)<<endl;
}