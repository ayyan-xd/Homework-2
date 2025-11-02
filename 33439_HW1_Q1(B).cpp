#include<iostream>
using namespace std;
 double w=4.2, b=1.4 , learningRate=0.01 , y=0.0 , e=0.0 , t=0.0;
double prediction(int x){
    return w*x+b;
}
double target(int x){
    return 2*(x*x)-4;
}
int main(){
  int x[10];
  int count=0;
  double accu=0.0;
   cout<<"Enter values for x : ";
   for(int i=0 ; i<10 ; i++){
    cin>>x[i];
   }
   for(int i=0 ; i<10 ; i++){
    bool isCorrect=false;
    y=prediction(x[i]);
    t=target(x[i]);
    cout<<"x="<<x[i]<<" y="<<y<<" t="<<t<<",";
    if((y-t)<=1.0 && (y-t)>=-1.0){
    isCorrect=true;
    }
     if(isCorrect){
            cout<<" Correct";
            count++;
         }
         else{
            cout<<" Incorrect";
         }
         cout<<endl;
         }
         accu=(count/10.0)*100;
        cout<<"Accuracy : "<<accu<<"%";
         return 0;
} 