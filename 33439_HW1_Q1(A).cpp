#include<iostream>
using namespace std;
int main(){
    long double w=0.0 , b=0.0 , learningRate=0.01 , x=3.0 , y=0.0 , e=0.0 , target=14.0;
    for(int i=0 ; i<=1000 ; i++){
        y=w*x+b;
        e=target-y;
        if(i%100==0){
            cout<<"Step "<<i<<" : Prediction : "<<y<<" Error : "<<e<<endl;     
        }
        w=w+learningRate*e*x;
        b=b+learningRate*e;
        y=w*x+b;

    }
    cout<<"Final prediction at x="<<x<<" : "<<y<<endl<<"Target value : "<<target<<endl<<"Final w="<<w<<" b="<<b;
    return 0;
}