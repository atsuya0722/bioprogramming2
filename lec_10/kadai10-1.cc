#include<iostream>
#include<vector>
#include<bitset>
#include<fstream>
#include<string>
using namespace std;

int main(void){
    vector<int> cell; cell.resize(401);
    cell[200]=1;
    vector<int> next; next.resize(401);
    int rule_num;
    cin >> rule_num;

    ofstream fout("rule" + to_string(rule_num) + ".txt");

    bitset<8> binary(rule_num);
    int index;

    for(int i=0; i<=200; i++){
        for(int j=0; j<401; j++){
            if(cell[j]==1){
                fout << "#";
            }else{
                fout << " ";
            }
        }
        fout << endl;
        if(i==200) break;

        index=cell[400]*4+cell[0]*2+cell[1];
        next[0]=binary[index];
        for(int j=1; j<400; j++){
            index=cell[j-1]*4+cell[j]*2+cell[j+1];
            next[j]=binary[index];
        }
        index=cell[399]*4+cell[400]*2+cell[0];
        next[400]=binary[index];
        for(int j=0; j<401; j++){
            cell[j]=next[j];
            next[j]=0;
        }
    }
    fout.close();
    return 0;
}