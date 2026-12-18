#include <iostream>
#include <vector>
using namespace std;

void reverse(vector<int>& arr,int k){
    for(int i=0;i<=arr.size()-1;i+=k){
        int left=i;
        int right=min(i+k-1,(int)arr.size()-1);
        while(left<right){
            swap(arr[left++],arr[right--]);
        }
    }
}

int main(){
    vector<int> arr={1,2,3,4,5,6,7,8,9,10,11,12,13};
    reverse(arr,5);
    for(int i=0;i<arr.size();i++){
        cout<<arr[i]<<" ";
    }
    return 0;
}
