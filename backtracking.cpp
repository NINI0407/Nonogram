#include <stdio.h>
#include <string>
#include <stdlib.h>
#include <stdio.h>
#include <string>
#include <stdlib.h>
#include <stdbool.h>
#include <iostream>
#include <vector>
#include <array>
#include <map>
#include "lineSolving.h"
#include "fp.h"
#include "backtracking.h"

#define PUZZLESIZE 25
#define DESCRIPTIONSIZE 50

using namespace std;

backtracking::backtracking(array<array<char, PUZZLESIZE>, PUZZLESIZE> _G, array<vector<int>, DESCRIPTIONSIZE> D)
{
    G = _G;
    this->D = D;
}

string backtracking::backTracking(array<array<char, PUZZLESIZE>, PUZZLESIZE> _G)
{
    fp fObj(_G, D);
    fObj.fp1();
    status = fObj.getStatus();
    _G = fObj.getG();

    // cout << status << "\n";

    if (status == "CONFLICT" || status == "SOLVED")
    {
        G = fObj.getG();
        return status;
    }

    array<int, 2> p = choosePixel(_G);
    int i = p[0], j = p[1];

    array<array<char, PUZZLESIZE>, PUZZLESIZE> G0 = _G;
    G0[i][j] = '0'; // 會backtrack所以不能直接改class private變數
    string statusBK = backTracking(G0);
    if (statusBK == "SOLVED")
    {
        return statusBK;
    }

    array<array<char, PUZZLESIZE>, PUZZLESIZE> G1 = _G;
    G1[i][j] = '1';
    return backTracking(G1);
}

array<int, 2> backtracking::choosePixel(array<array<char, PUZZLESIZE>, PUZZLESIZE> G)
{
    array<int, 2> point;
    for (int i = 0; i < PUZZLESIZE; i++)
    {
        for (int j = 0; j < PUZZLESIZE; j++)
        {
            if (G[i][j] == 'u')
            {
                point[0] = i;
                point[1] = j;

                return point;
            }
        }
    }
    return {};
}

void backtracking::setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G)
{
    this->G = G;
}
array<array<char, PUZZLESIZE>, PUZZLESIZE> backtracking::getG()
{
    return G;
}

string backtracking::getStatus()
{
    return status;
}