#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
//https://leetcode.com/problems/minimum-moves-to-equal-array-elements/
class Solution {
public:
    int minMoves(vector<int>& nums) {
        int n = nums.size();
        int sum = accumulate(nums.begin(),nums.end(),0);
        int minele = *min_element(nums.begin(),nums.end());
        return sum-(n*minele);
    }
};
int main(){
    int n;
    cin>>n;
    vector<int> nums(n);
    for(int i=0;i<n;i++){
        cin>>nums[i];
    }
    Solution s;
    cout<<s.minMoves(nums)<<endl;
}