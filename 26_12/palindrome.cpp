#include <iostream>
using namespace std;

/*bool is_palindrome(int n){
    string str=to_string(n);
    int left=0;
    int right=str.size()-1;
    while(left<right){
        if(str[left]!=str[right]){
            return false;
        }
        left++;
        right--;
    }
    return true;
}*/

bool is_palindrome(int n,string str,int left,int right);

bool is_palindrome(int n){
    string str=to_string(n);
    int left=0;
    int right=str.size()-1;
    return is_palindrome(n,str,left,right);
}

bool is_palindrome(int n,string str,int left,int right){
    if(left<right){
        if(str[left]!=str[right]){
            return false;
        }
    }
    if(left>=right){
        return true;
    }
    return is_palindrome(n,str,left+1,right-1);
}

int main(){
    int n=10000;
    for(int i=1;i<=n;i++){
        if(is_palindrome(i)){
            cout<<i<<" ";
        }
    }
    return 0;
}






