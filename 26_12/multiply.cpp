#include <iostream>
#include <vector>
using namespace std;

/*void multiply(vector<int>& arr){
    int before=1;
    for(int i=0;i<arr.size();i++){
        int temp=arr[i];
        int next=(i==arr.size()-1)?1:arr[i+1];
        arr[i]=before*arr[i]*next;
        before=temp;
    }
}*/

void multiply(vector<int>& arr,int before,int step);

void multiply(vector<int>& arr){
    int before=1;
    int step=1;
    multiply(arr,before,step);
}

void multiply(vector<int>& arr,int before,int step){
    int temp=arr[step-1];
    int next=(step==arr.size())?1:arr[step];
    arr[step-1]=before*arr[step-1]*next;
    before=temp;
    cout<<"step "<<step<<": ";
    for(int i=0;i<arr.size();i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
    step++;
    if(step>arr.size()){
        return;
    }
    multiply(arr,before,step);
}

int main(){
    vector<int> arr={1,2,3,4,5};
    for(int i=0;i<arr.size();i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
    multiply(arr);
    for(int i=0;i<arr.size();i++){
        cout<<arr[i]<<" ";
    }
    return 0;
}



