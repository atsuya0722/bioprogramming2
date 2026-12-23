#include<iostream>
#include<vector>
#include<random>
#include<fstream>
#include<cmath>
using namespace std;

enum State{
    S=0,I,R,D,V,VI
};

int main(void){
    /*beta:感染者からの感染確率　gamma:普通の免疫獲得率　delta:普通の死亡率　omega:RからSに戻る確率 epsilon:ワクチン接種の確率 zeta:未接種者に対するワクチン接種者の感染比率 eta:未接種者に対するワクチン接種者の死亡比率*/
    double beta=0.3, gamma=0.05, delta=0.001, omega=0.001, epsilon=0.3, zeta=0.1, eta=0.1;
    int N=50;
    vector<vector<int>> board(50,vector<int>(N,S));
    vector<vector<int>> next(50,vector<int>(N,S));

    random_device rnd;
    mt19937 mt(rnd());
    uniform_int_distribution<> pos(0, N-1);
    uniform_real_distribution<> dist(0.0, 1.0);

    int count = 0;
    while(count < 2){
        int x = pos(mt);
        int y = pos(mt);

        if(board[x][y] == S){
            board[x][y] = I;
            count++;
        }
    }

    ofstream out("SIRupdate.csv");

    if(!out){
        cerr << "Cannot open file" << endl;
        return 1;
    }

    int step = 0;

    while(true){
        int s_count=0;
        int i_count=0;
        int r_count=0;
        int d_count=0;
        int v_count=0;
        int vi_count=0;

        for(int x = 0; x < N; x++){
            for(int y = 0; y < N; y++){
                if(board[x][y]==S){
                    s_count++;
                }else if(board[x][y]==I){
                    i_count++;
                }else if(board[x][y]==R){
                    r_count++;
                }else if(board[x][y]==D){
                    d_count++;
                }else if(board[x][y]==V){
                    v_count++;
                }else{
                    vi_count++;
                }
            }
        }

        out << step << ","
        << (double)s_count/(N*N) << ","
        << (double)i_count/(N*N) << ","
        << (double)r_count/(N*N) << ","
        << (double)d_count/(N*N) << ","
        << (double)v_count/(N*N) << ","
        << (double)vi_count/(N*N) <<endl;

        if(i_count + vi_count == 0){
            break;
        }

        double r; /*乱数保持用の変数*/
        for(int x = 0; x < N; x++){
            for(int y = 0; y < N; y++){

                
                if(board[x][y] == S){
                    int infected = 0;

                    for(int u = x-1; u <= x+1; u++){
                        for(int v = y-1; v <= y+1; v++){

                            if(u == x && v == y){
                                continue;
                            }
                            if(u < 0 || u >= N ||
                               v < 0 || v >= N){
                                continue;
                            }

                            if(board[u][v] == I || board[u][v] == VI){
                                infected++;
                            }
                        }
                    }

                    double p = 1.0 - pow(1.0-beta, infected);
                    r = dist(mt);
                    if(r < p){
                        next[x][y] = I;
                    }else if(dist(mt) < epsilon){
                        next[x][y] = V;
                    }else{
                        next[x][y] = S;
                    }

                }else if(board[x][y] == V){
                    int v_infected = 0;

                    for(int u = x-1; u <= x+1; u++){
                        for(int v = y-1; v <= y+1; v++){

                            if(u == x && v == y){
                                continue;
                            }
                            if(u < 0 || u >= N ||
                               v < 0 || v >= N){
                                continue;
                            }

                            if(board[u][v] == I || board[u][v] == VI){
                                v_infected++;
                            }
                        }
                    }

                    double p = (1.0 - pow(1.0-beta, v_infected))*zeta;
                    r = dist(mt);
                    if(r < p){
                        next[x][y] = VI;
                    }else{
                        next[x][y] = V;
                    }
                }else if(board[x][y] == I){
                    r=dist(mt);
                    if(r < delta){
                        next[x][y] = D;
                    }else if(r < delta+gamma){
                        next[x][y] = R;
                    }
                    else{
                        next[x][y] = I;
                    }

                }else if(board[x][y] == VI){
                    r=dist(mt);
                    if(r < delta*eta){
                        next[x][y] = D;
                    }else if(r < delta*eta + gamma){
                        next[x][y] = R;
                    }else{
                        next[x][y] = VI;
                    }
                }else if(board[x][y] == R){
                    r=dist(mt);
                    if(r < omega){
                        next[x][y] = S;
                    }else{
                        next[x][y] = R;
                    }
                }else{
                    next[x][y] = D;
                }
            }
        }

        board = next;
        step++;
    }

    out.close();

    cout << "終了ステップ: " << step << endl;

    return 0;

}


/*beta:感染者からの感染確率　
gamma:普通の免疫獲得率　
delta:普通の死亡率　
omega:RからSに戻る確率 
epsilon:ワクチン接種の確率 
zeta:未接種者に対するワクチン接種者の感染比率 
eta:未接種者に対するワクチン接種者の死亡比率
のように変数を設定しモデルを発展させた。*/