#include <bits/stdc++.h>
using namespace std;
vector <int> segTree;
void build_tree(int arr[],int i,int low ,int high){
    if(low==high){
        segTree[i]=arr[low];
        return;
    }
    int mid = low+(high-low)/2;
    build_tree(arr,2*i+1,low,mid); //lst
    build_tree(arr,2*i+2,mid+1,high); //rst
    segTree[i]=max(segTree[2*i+1],segTree[2*i+2]);
}
int get_max(int i,int low,int high,int &l,int &r){
    if(r<low||l>high) return INT_MIN;
    if(low>=l&&high<=r){
        return segTree[i];  
    }
    int mid = low+(high-low)/2;
    int leftmax=get_max(2*i+1,low,mid,l,r);
    int rightmax=get_max(2*i+2,mid+1,high,l,r);
    return max(leftmax,rightmax); 

}
int main(){
    int arr[]={1,4,2,8,6,4,9,3};
    int n =  sizeof(arr)/4;
    segTree.resize(4*n);
    build_tree(arr,0,0,n-1);
    int l,r;
    
    int q;cin>>q;
    while(q--){
        cout<<"enter the range : "<<endl;
    cin>>l>>r;
    cout<<get_max(0,0,n-1,l,r)<<endl;
    }
     
}