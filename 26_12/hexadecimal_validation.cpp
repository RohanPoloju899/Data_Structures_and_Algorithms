#include <iostream>
#include <regex>
using namespace std;

int main(){
    string str;
    regex format("([0-9A-F]{2}){7}");
    while(true){
        cout<<"Enter a number: ";
        cin>>str;
        if(str=="exit"){
            cout<<"exiting the system";
            break;
        }
        if(regex_match(str,format)){
            cout<<"Number you entered: "<<str<<", valid one"<<endl;
            for(int i=0;i<str.size();i++){
                if(i%2==0){
                    cout<<(i/2)<<" byte: ";
                }
                cout<<str[i];
                if((i>0)&&(i%2==1)){
                    cout<<endl;
                }
            }
        }
        else{
            cout<<"invalid number"<<endl;
        }
        
    }
}
