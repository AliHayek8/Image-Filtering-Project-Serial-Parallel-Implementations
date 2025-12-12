#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <chrono>
#include <pthread.h>
using namespace std;

struct Args{
    int id, nthreads, rows, cols, divisor;
    const vector<vector<int>> *A;
    vector<vector<int>> *B;
    int K[3][3];
};

int clampv(int v){
    return v < 0 ? 0 : (v > 255 ? 255 : v);
}

void* work(void* a){
    Args* ar = (Args*)a;

    int start = 1 + ( (ar->rows - 2) * ar->id ) / ar->nthreads;
    int end   = 1 + ( (ar->rows - 2) * (ar->id + 1) ) / ar->nthreads;

    if(start < 1) start = 1;
    if(end > ar->rows - 1) end = ar->rows - 1;

    auto &A = *ar->A;
    auto &B = *ar->B;
    int div = ar->divisor;

    for(int r = start; r < end; r++){
        for(int c = 1; c < ar->cols - 1; c++){
            long long sum = 0;
            for(int i = -1; i <= 1; i++)
                for(int j = -1; j <= 1; j++)
                    sum += A[r+i][c+j] * ar->K[i+1][j+1];

            int val = (int)round((double)sum / div);
            B[r][c] = clampv(val);
        }
    }

    return nullptr;
}

int main(int argc, char** argv){
    if(argc != 5){
        cerr << "Usage: papply_filter input.txt mask.txt output.txt nthreads\n";
        return 1;
    }

    string infile = argv[1], maskfile = argv[2], outfile = argv[3];
    int nthreads = stoi(argv[4]);

    // Read image
    ifstream fin(infile);
    if(!fin){ cerr << "Cannot open input file.\n"; return 1; }

    int rows, cols;
    fin >> rows >> cols;

    vector<vector<int>> A(rows, vector<int>(cols));
    for(int r=0; r<rows; r++)
        for(int c=0; c<cols; c++)
            fin >> A[r][c];

    fin.close();

    // Read mask
    ifstream fm(maskfile);
    if(!fm){ cerr << "Cannot open mask file.\n"; return 1; }

    int K[3][3];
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

    // Prepare output image
    vector<vector<int>> B(rows, vector<int>(cols));

    // Copy borders
    for(int r=0; r<rows; r++){
        B[r][0] = A[r][0];
        B[r][cols-1] = A[r][cols-1];
    }

    for(int c=0; c<cols; c++){
        B[0][c] = A[0][c];
        B[rows-1][c] = A[rows-1][c];
    }

    vector<pthread_t> threads(nthreads);
    vector<Args> args(nthreads);

    auto t0 = chrono::high_resolution_clock::now();

    // Launch threads
    for(int i=0; i<nthreads; i++){
        args[i].id = i;
        args[i].nthreads = nthreads;
        args[i].rows = rows;
        args[i].cols = cols;
        args[i].A = &A;
        args[i].B = &B;
        args[i].divisor = divisor;

        for(int x=0; x<3; x++)
            for(int y=0; y<3; y++)
                args[i].K[x][y] = K[x][y];

        pthread_create(&threads[i], nullptr, work, &args[i]);
    }

    // Join threads
    for(int i=0; i<nthreads; i++)
        pthread_join(threads[i], nullptr);

    auto t1 = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double>(t1 - t0).count();

    cout << "Elapsed (pthreads): " << elapsed << " seconds\n";

    // Write output
    ofstream fout(outfile);
    fout << rows << " " << cols << "\n";

    for(int r=0; r<rows; r++){
        for(int c=0; c<cols; c++){
            fout << B[r][c];
            if(c + 1 < cols) fout << "\t";
        }
        fout << "\n";
    }

    fout.close();

    return 0;
}

