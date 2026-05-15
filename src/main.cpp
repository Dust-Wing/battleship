#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

namespace BattleShip{

class Ship{
private:
    char ch;
    int sz;
    int hit;
public:
    Ship(){
        ch='?';
        sz=0;
        hit=0;
    }
    Ship(char c,int s){
        ch=c;
        sz=s;
        hit=0;
    }
    char getCh(){
        return ch;
    }
    int getSz(){
        return sz;
    }
    void addHit(){
        hit++;
    }
    bool dead(){
        return hit>=sz;
    }
};

class Board{
private:
    int r;
    int c;
    vector<vector<char>> b;
    vector<vector<char>> s;
public:
    Board(){
        r=0;
        c=0;
    }
    Board(int rr,int cc){
        r=rr;
        c=cc;
        b=vector<vector<char>>(r,vector<char>(c,'*'));
        s=vector<vector<char>>(r,vector<char>(c,'*'));
    }
    bool in(int x,int y){
        return x>=0&&x<r&&y>=0&&y<c;
    }
    bool seen(int x,int y){
        return s[x][y]!='*';
    }
    bool can(int x,int y,char d,int n){
        if(d=='h'){
            if(y+n>c){
                return false;
            }
            for(int i=0;i<n;i++){
                if(b[x][y+i]!='*'){
                    return false;
                }
            }
        }else{
            if(x+n>r){
                return false;
            }
            for(int i=0;i<n;i++){
                if(b[x+i][y]!='*'){
                    return false;
                }
            }
        }
        return true;
    }
    void put(int x,int y,char d,char z,int n){
        if(d=='h'){
            for(int i=0;i<n;i++){
                b[x][y+i]=z;
            }
        }else{
            for(int i=0;i<n;i++){
                b[x+i][y]=z;
            }
        }
    }
    char fire(int x,int y){
        if(b[x][y]=='*'){
            s[x][y]='O';
            return '*';
        }
        s[x][y]='X';
        return b[x][y];
    }
    void showOwn(){
        cout<<"  ";
        for(int j=0;j<c;j++){
            cout<<j;
            if(j+1<c){
                cout<<" ";
            }
        }
        cout<<'\n';
        for(int i=0;i<r;i++){
            cout<<i<<" ";
            for(int j=0;j<c;j++){
                cout<<b[i][j];
                if(j+1<c){
                    cout<<" ";
                }
            }
            cout<<'\n';
        }
    }
    void showShot(){
        cout<<"  ";
        for(int j=0;j<c;j++){
            cout<<j;
            if(j+1<c){
                cout<<" ";
            }
        }
        cout<<'\n';
        for(int i=0;i<r;i++){
            cout<<i<<" ";
            for(int j=0;j<c;j++){
                cout<<s[i][j];
                if(j+1<c){
                    cout<<" ";
                }
            }
            cout<<'\n';
        }
    }
};

class Player{
private:
    string nm;
    Board bd;
    vector<Ship> sh;
public:
    Player(){
    }
    Player(string n,int r,int c,vector<Ship> v){
        nm=n;
        bd=Board(r,c);
        sh=v;
    }
    string name(){
        return nm;
    }
    void place(){
        for(int i=0;i<(int)sh.size();i++){
            for(int j=i+1;j<(int)sh.size();j++){
                if(sh[j].getCh()<sh[i].getCh()){
                    Ship t=sh[i];
                    sh[i]=sh[j];
                    sh[j]=t;
                }
            }
        }
        for(int i=0;i<(int)sh.size();i++){
            bool ok=false;
            while(!ok){
                cout<<nm<<"'s board"<<'\n';
                bd.showOwn();
                cout<<nm<<", place ship "<<sh[i].getCh()<<" of size "<<sh[i].getSz()<<'\n';
                cout<<"Enter H for horizontal or V for vertical:"<<'\n';
                string d;
                getline(cin,d);
                if(d.size()!=1||(d[0]!='H'&&d[0]!='h'&&d[0]!='V'&&d[0]!='v')){
                    cout<<"Invalid direction"<<'\n';
                    continue;
                }
                char dir=tolower(d[0]);
                cout<<"Enter row and column:"<<'\n';
                string ln;
                getline(cin,ln);
                stringstream ss(ln);
                int x,y;
                string more;
                if(!(ss>>x>>y)||ss>>more){
                    cout<<"Invalid coordinate"<<'\n';
                    continue;
                }
                if(!bd.in(x,y)){
                    cout<<"Invalid coordinate"<<'\n';
                    continue;
                }
                if(!bd.can(x,y,dir,sh[i].getSz())){
                    cout<<"Ship cannot be placed there"<<'\n';
                    continue;
                }
                bd.put(x,y,dir,sh[i].getCh(),sh[i].getSz());
                ok=true;
            }
        }
    }
    bool alive(){
        for(int i=0;i<(int)sh.size();i++){
            if(!sh[i].dead()){
                return true;
            }
        }
        return false;
    }
    void turn(Player& e){
        bool ok=false;
        while(!ok){
            cout<<nm<<"'s shots"<<'\n';
            e.bd.showShot();
            cout<<nm<<", enter row and column to fire:"<<'\n';
            string ln;
            getline(cin,ln);
            stringstream ss(ln);
            int x,y;
            string more;
            if(!(ss>>x>>y)||ss>>more){
                cout<<"Invalid move"<<'\n';
                continue;
            }
            if(!e.bd.in(x,y)){
                cout<<"Invalid move"<<'\n';
                continue;
            }
            if(e.bd.seen(x,y)){
                cout<<"You already fired there"<<'\n';
                continue;
            }
            char z=e.bd.fire(x,y);
            if(z=='*'){
                cout<<nm<<" missed"<<'\n';
            }else{
                cout<<nm<<" hit "<<e.nm<<"'s "<<z<<" ship"<<'\n';
                for(int i=0;i<(int)e.sh.size();i++){
                    if(e.sh[i].getCh()==z){
                        e.sh[i].addHit();
                        if(e.sh[i].dead()){
                            cout<<nm<<" destroyed "<<e.nm<<"'s "<<z<<" ship"<<'\n';
                        }
                    }
                }
            }
            ok=true;
        }
    }
};

}

int main(int argc,char** argv){
    using namespace BattleShip;
    if(argc<2){
        cout<<"Missing configuration file"<<'\n';
        return 1;
    }
    ifstream fin(argv[1]);
    if(!fin){
        cout<<"Could not open configuration file"<<'\n';
        return 1;
    }
    int r,c,n;
    fin>>r>>c>>n;
    vector<Ship> v;
    for(int i=0;i<n;i++){
        char ch;
        int sz;
        fin>>ch>>sz;
        v.push_back(Ship(ch,sz));
    }
    string a,b;
    cout<<"Player 1, enter your name:"<<'\n';
    getline(cin,a);
    if(a==""){
        getline(cin,a);
    }
    cout<<"Player 2, enter your name:"<<'\n';
    getline(cin,b);
    Player p1(a,r,c,v);
    Player p2(b,r,c,v);
    p1.place();
    p2.place();
    while(p1.alive()&&p2.alive()){
        p1.turn(p2);
        if(!p2.alive()){
            break;
        }
        p2.turn(p1);
    }
    if(p1.alive()){
        cout<<p1.name()<<" won"<<'\n';
    }else{
        cout<<p2.name()<<" won"<<'\n';
    }
    return 0;
}
