#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <chrono>
using namespace std;

int main(int argc, char** argv){
    if(argc != 4){
        cerr << "Usage: " << argv[0] << " input_image.txt mask.txt output_image.txt\n";
        return 1;
    }

    string infile = argv[1], maskfile = argv[2], outfile = argv[3];

    ifstream fin(infile);
    if(!fin){ cerr<<"Cannot open "<<infile<<"\n"; return 1; }

    int rows, cols;
    fin >> rows >> cols;

    vector<vector<int>> A(rows, vector<int>(cols));
    for(int r=0;r<rows;r++)
        for(int c=0;c<cols;c++)
            fin >> A[r][c];

    fin.close();

    ifstream fm(maskfile);
    if(!fm){ cerr<<"Cannot open "<<maskfile<<"\n"; return 1; }

    vector<vector<int>> K(3, vector<int>(3));
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            fm >> K[i][j];

    int divisor;
    if(!(fm >> divisor)){
        int s = 0;
        for(int i=0;i<3;i++)
            for(int j=0;j<3;j++)
                s += K[i][j];
        divisor = (s == 0 ? 1 : s);
    }

    fm.close();

    vector<vector<int>> B(rows, vector<int>(cols));

    auto t0 = chrono::high_resolution_clock::now();

    for(int r=0;r<rows;r++){
        for(int c=0;c<cols;c++){
            if(r==0 || c==0 || r==rows-1 || c==cols-1){
                B[r][c] = A[r][c];
            } else {
                long long sum = 0;
                for(int i=-1;i<=1;i++)
                    for(int j=-1;j<=1;j++)
                        sum += A[r+i][c+j] * K[i+1][j+1];

                int val = (int)round((double)sum / divisor);
                if(val < 0) val = 0;
                if(val > 255) val = 255;
                B[r][c] = val;
            }
        }
    }

    auto t1 = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double>(t1 - t0).count();

    cout << "Elapsed (serial): " << elapsed << " seconds\n";

    ofstream fout(outfile);
    fout << rows << " " << cols << "\n";
    for(int r=0;r<rows;r++){
        for(int c=0;c<cols;c++){
            fout << B[r][c];
            if(c+1<cols) fout << "\t";
        }
        fout << "\n";
    }

    fout.close();
    return 0;
}

