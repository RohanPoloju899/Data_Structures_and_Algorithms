/*
Reverses an array in consecutive groups of k elements. If the last group contains fewer than k elements, it reverses that group too.

Example:
- Input: {1,2,3,4,5,6,7,8,9,10,11,12,13}, k = 5
- Output: {5,4,3,2,1,10,9,8,7,6,13,12,11}
Complexity:
- Time: \(O(n)\)
- Auxiliary Space: \(O(1)\)
Approach: Iterative, in-place reversal using two pointers.
*/


#include <iostream>
#include <vector>
using namespace std;

/*void reverse(vector<int>& arr,int k){
    for(int i=0;i<=arr.size()-1;i+=k){
        int left=i;
        int right=min(i+k-1,(int)arr.size()-1);
        while(left<right){
            swap(arr[left++],arr[right--]);
        }
    }
}*/

void reverse(vector<int>& arr,int k,int i);

void reverse(vector<int>& arr,int k){
    int i=0;
    reverse(arr,k,i);
}

void reverse(vector<int>& arr,int k,int i){
    int left=i;
    int right=min(i+k-1,(int)arr.size()-1);
    while(left<right){
        swap(arr[left++],arr[right--]);
    }
    if(i>arr.size()){
        return;
    }
    reverse(arr,k,i+=k);
}


int main(){
    vector<int> arr={1,2,3,4,5,6,7,8,9,10,11,12,13};
    reverse(arr,5);
    for(int i=0;i<arr.size();i++){
        cout<<arr[i]<<" ";
    }
    return 0;
}
