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

void fun(vector<int>& arr,int left,int right){
    if(left>=right){
        return;
    }
    swap(arr[left],arr[right]);
    left++;
    right--;
    
    fun(arr,left,right);
}

void reverse(vector<int>& arr,int k,int i);

void reverse(vector<int>& arr,int k){
    int i=0;
    reverse(arr,k,i);
}

void reverse(vector<int>& arr,int k,int i){
    if(i>=arr.size()){
        return;
    }
    int left=i;
    int right=min(i+k-1,(int)arr.size()-1);
    /*while(left<right){
        swap(arr[left++],arr[right--]);
    }*/
    fun(arr,left,right);
    reverse(arr,k,i+=k);
}


int main(){
    vector<int> arr={1,2,3,4,5,6,7,8,9,10,11,12,13,14};
    reverse(arr,5);
    for(int i=0;i<arr.size();i++){
        cout<<arr[i]<<" ";
    }
    return 0;
}
