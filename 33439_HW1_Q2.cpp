#include<iostream>
#include<iomanip>
#include<cstdlib>
#include<ctime>
using namespace std;
int main(){
    srand(time(0));
    constexpr int side=6;
    constexpr int dice_max=100;
    constexpr int sum_max=side*dice_max;
    int d;
    int n;
    cout<<"Enter number of dice and number of rolls: ";
    if(!(cin>>d>>n)){ 
        return 0;
    }
    if(d<0 || d>dice_max || n<0){ 
        return 0;
    }
    int freq[sum_max+1]={0};
    for(long long i=0 ; i<n ; i++){
        int sum=0;
        for(int j=0; j<d; j++){
            sum+=(rand()%side)+1;
        } 
        ++freq[sum];
    }
for(int i=d ; i<=d*side ; i++){
        cout<<setw(3)<<i<<": ";
        for(int k=0 ; k<freq[i] ; k++){
        cout<<"*";
        }
        cout<<endl;
    }
    return 0;
}