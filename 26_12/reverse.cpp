#include <iostream>
#include <vector>
using namespace std;

void reverse(vector<int>& arr,int left,int right);

void reverse(vector<int>& arr){
    int left=0;
    int right=arr.size()-1;
    reverse(arr,left,right);
}

void reverse(vector<int>& arr,int left,int right){
    int temp=arr[left];
    arr[left]=arr[right];
    arr[right]=temp;
    left++;
    right--;
    if(left>=right){
        return;
    }
    reverse(arr,left,right);
}

int main(){
    vector<int> arr={1,2,3,4,5,6,7,8,9,10,11,12,13};
    reverse(arr);
    for(int i=0;i<arr.size();i++){
        cout<<arr[i]<<" ";
    }
    return 0;
}



