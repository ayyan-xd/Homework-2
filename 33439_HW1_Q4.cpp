#include<iostream>
#include<iomanip>
#include<cstdlib>
#include<ctime>
using namespace std;
const int dr[4]={-1, 1, 0, 0};
const int dc[4]={0, 0, -1, 1};
void init(int world[][100], int days[][100], int W, int H) {
    for(int i=0; i<H; i++)
    for(int j=0; j<W; j++){
        world[i][j]=0;
        days[i][j]=0;
    }
}
void shuffle(int world[][100], int W, int H, int I, int index[]){
    int total=W*H;
    for(int i=0; i<total; i++) index[i]=i;
    for(int i=total-1; i>0; i--){
        int j=rand()%(i+1);
        int temp=index[i];
        index[i]=index[j];
        index[j]=temp;
    }
    for(int k=0; k<I && k<total; k++){
        int idx=index[k];
        int r=idx/W;
        int c=idx%W;
        world[r][c]=1+(rand()%9);
    }
}
void show(int world[][100], int W, int H, const char* title){
    cout<<title<<"\n";
    for(int r=0; r<H;r++){
    for(int c=0; c<W ; c++){
            int s=world[r][c];
            char ch='.';
            if(s>=1 && s<=9) ch=char('0'+s);
            else if(s==-1) ch='R';
            else if(s==10) ch='X';
            cout<<ch;
        }
        cout<<'\n';
    }
    cout<<'\n';
}
int hasInfectedNeighbor(int world[][100], int r, int c, int W, int H){
    for(int k=0; k<4; k++) {
        int nr=r+dr[k], nc=c+dc[k];
        if(nr<0 || nr>=H || nc<0 || nc>= W) continue;
        int ns=world[nr][nc];
        if(ns>=1 && ns<=9) return 1;
    }
    return 0;
}
void simulate(int world[][100], int days[][100], int W, int H, double P, double w){
    const int R=5;
    const int T=30;
    static int new_world[100][100];
    static int new_days[100][100];
    for(int day=1; day<=T; day++){
    for(int r=0; r<H; r++)
    for(int c=0; c<W; c++){
        new_world[r][c]=world[r][c];
        new_days[r][c]=days[r][c];
            }
    for(int r=0; r<H; r++){
    for(int c=0; c<W; c++){
        int s=world[r][c];
        if(s==0){
        if(hasInfectedNeighbor(world, r, c, W, H)){
            double roll=(double)rand()/RAND_MAX;
        if(roll<=P){
        int severity=1;
        for(int k=0; k<4; k++) {
            int nr=r+dr[k], nc=c+dc[k];
            if(nr<0 || nr>=H || nc<0 || nc>=W) continue;
            int ns = world[nr][nc];
            if(ns >= 1 && ns<=9 && ns>severity) severity=ns;
                }
            new_world[r][c]=severity;
            new_days[r][c]=0;
                    }
                }
          } else if(s>=1 && s<=9){
                double roll = (double)rand() / RAND_MAX;
                if(roll <= w){
                if(s == 9){
                new_world[r][c]=10;
                new_days[r][c]=0;
                continue;
            } else new_world[r][c]=s+1;
                } 
                else new_world[r][c]=(s > 1)? s-1 : 1;
                new_days[r][c]=days[r][c]+1;
                if (new_days[r][c]>= R) {
                    new_world[r][c]=-1;
                    new_days[r][c]=0;
                }
            }
        }
    }
        for(int r=0; r<H; r++)
        for(int c=0; c < W; c++) {
            world[r][c]=new_world[r][c];
            days[r][c]=new_days[r][c];
            }
        int healthy=0,infected=0, recovered=0, dead=0;
        for(int r=0; r<H; r++)
        for(int c=0; c < W; c++) {
            int s=world[r][c];
            if(s==0) healthy++;
            else if(s>=1 && s<=9) infected++;
            else if(s==10) dead++;
            else if(s==-1) recovered++;
            }
        cout<<"Day "<<day<<" || Healthy: "<<healthy<<" || Infected: "<<infected<< " || Recovered: "<<recovered<< " || Dead: "<<dead<<'\n';
    }
}
int main(){
    srand(time(0));
    int W, H, I;
    double P, w;
    cout<<"Enter X size: "; 
    cin>>W;
    cout<<"Enter Y size: "; 
    cin>>H;
    cout<<"Enter initially infected: "; 
    cin>>I;
    cout<<"Enter infection probability: "; 
    cin>>P;
    cout<<"Enter worsening probability: ";
     cin>>w;
    static int world[100][100], days[100][100], index[100 * 100];
    init(world, days, W, H);
    shuffle(world, W, H, I, index);
    show(world, W, H, "Initial State:");
    simulate(world, days, W, H, P, w);
    show(world, W, H, "Final State:");
    return 0;
}