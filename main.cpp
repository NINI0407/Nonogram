#include <stdio.h>
#include <string>
#include <stdlib.h>
#include <stdbool.h>
#include <iostream>
#include <vector>
#include <array>
#include <map>
#include <chrono>

#include "readD.h"
#include "lineSolving.h"
#include "fp.h"
#include "writeG.h"
#include "backtracking.h"

#define PUZZLESIZE 25
#define DESCRIPTIONSIZE 50

using namespace std;
using namespace std::chrono;

writeG wObj;


int main()
{
    for (int t = 0; t < 1000; t++)
    {
        // 取得開始時間
        auto start = high_resolution_clock::now();

        array<array<char, PUZZLESIZE>, PUZZLESIZE> G;
        string status = "";

        for (int i = 0; i < PUZZLESIZE; i++)
        {
            for (int j = 0; j < PUZZLESIZE; j++)
            {
                G[i][j] = 'u';
            }
        }

        readD rObj;
        array<vector<int>, DESCRIPTIONSIZE> D = rObj.getData(t);

        backtracking bObj(G, D);
        status = bObj.backTracking(G);
        G = bObj.getG();

        // cout << status << "\n";

        // lineSolving lObj(G, D);
        // lObj.propagate();
        // G = lObj.getG();
        // status = lObj.getStatus();
        // wObj.setData(t + 1, G, 0);
        
        // fp fObj(G, D);
        // fObj.fp1();
        // G = fObj.getG();
        // wObj.setData(t + 1, G, 0);

        if (status == "SOLVED")
        {
            // G = bObj.getG();
            // 取得結束時間
            auto stop = high_resolution_clock::now();

            auto duration = duration_cast<seconds>(stop - start); // 計算秒
            double time = (double)duration.count();

            wObj.setData(t + 1, G, time);
        }
    }
    return 0;
}
