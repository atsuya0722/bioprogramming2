#include<iostream>
#include<vector>
#include<random>
#include<fstream>
#include<cmath>
using namespace std;

enum State{
    S=0,I,R
};

int main(void){
    double beta=0.3, gamma=0.05;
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

     ofstream out("SIR.csv");

    if(!out){
        cerr << "Cannot open file" << endl;
        return 1;
    }

    int step = 0;

    while(true){
        int s_count = 0;
        int i_count = 0;
        int r_count = 0;

        for(int x = 0; x < N; x++){
            for(int y = 0; y < N; y++){
                if(board[x][y] == S){
                    s_count++;
                }else if(board[x][y] == I){
                    i_count++;
                }else{
                    r_count++;
                }
            }
        }

        out << step << ","
        << (double)s_count/(N*N) << ","
        << (double)i_count/(N*N) << ","
        << (double)r_count/(N*N) << endl;

        if(i_count == 0){
            break;
        }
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

                            if(board[u][v] == I){
                                infected++;
                            }
                        }
                    }

                    double p = 1.0 - pow(1.0-beta, infected);

                    if(dist(mt) < p){
                        next[x][y] = I;
                    }else{
                        next[x][y] = S;
                    }

                }else if(board[x][y] == I){
                    if(dist(mt) < gamma){
                        next[x][y] = R;
                    }else{
                        next[x][y] = I;
                    }

                }else{
                    next[x][y] = R;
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
