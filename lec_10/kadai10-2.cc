#include<iostream>
#include<vector>
#include<unistd.h>
using namespace std;

int main(void){
    /*1が生、0が死*/
    vector<vector<int>> board(20,vector<int>(20,0));
    vector<vector<int>> next(20,vector<int>(20,0));

    int a; /*ブリンカーかグライダーを選ぶための変数*/
    cout << "1か2を入力していください。1：ブリンカー、2：グライダー" << endl;
    cin >> a;
    
    /*ブリンカー*/
    if(a==1){
        board[5][4]=1;
        board[5][5]=1;
        board[5][6]=1;
    }

    /*グライダー*/
    if(a==2){
        board[0][1]=1;
        board[1][2]=1;
        board[2][0]=1;
        board[2][1]=1;
        board[2][2]=1;
    }
    
    for(int i=0; i<=100; i++){
        /*出力*/
        for(int x=0; x<20; x++){
            for(int y=0; y<20; y++){
                if(board[x][y]==1){
                    cout << "#";
                }else{
                    cout << " ";
                }
            }
            cout << endl;
        }
        usleep(100000);
        system("clear");
        if(i==100){
            break;
        }

        /*状態遷移*/
        for(int x=0; x<20; x++){
            for(int y=0; y<20; y++){
                int alive_count=0;
                int dead_count=0;
                for(int u=x-1; u<=x+1; u++){
                    for(int v=y-1; v<=y+1; v++){
                            if(u<0 || u>19 || v<0 ||v>19){
                                dead_count++;
                            }else if(u==x && v==y){
                                continue;
                            }else if(board[u][v]==1){
                                alive_count++;
                            }else{
                                dead_count++;
                            }
                    }
                }
                if(board[x][y]==0 && alive_count==3){
                    next[x][y]=1;
                }else if(board[x][y]==1 && (alive_count==2 || alive_count==3)){
                    next[x][y]=1;
                }else{
                    next[x][y]=0;
                }
            }
        }
        board=next;
    }
    return 0;
}
