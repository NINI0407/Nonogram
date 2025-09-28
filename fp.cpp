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
#define PUZZLESIZE 25
using namespace std;

fp::fp(array<array<char, PUZZLESIZE>, PUZZLESIZE> _G, array<vector<int>, DESCRIPTIONSIZE> D){
    G = _G;
    this-> D = D;
}

void fp::fp1()
{
    int i = 0;
    while (true)
    {
        lineSolving lObj(G, D);
        lObj.propagate();
        status = lObj.getStatus();

        G = lObj.getG(); // upDateOnAllG();

        if (status == "SOLVED" || status == "CONFLICT")
        {
            return;
        }

        bool isBreak = false;

        for (i = 0; i < PUZZLESIZE; i++)
        {
            for (int j = 0; j < PUZZLESIZE; j++)
            {
                if (G[i][j] == 'u')
                {
                    status = probe(i, j);

                    if (status == "CONFLICT" || status == "SOLVED")
                    {
                        return;
                    }
                    else if (status == "PAINTED")
                    {
                        isBreak = true;
                        break;
                    }
                }
            }
            if (isBreak)
            {
                break;
            }
        }
        if (i == PUZZLESIZE)
        {
            return;
        }
    }
}

string fp::probe(int i, int j)
{
    string G0Status, G1Status;

    // 1 ProbG(0)
    G0 = G;
    G0[i][j] = '0';
    lineSolving G0Propagation(G0, D);
    G0Propagation.propagate();
    G0Status = G0Propagation.getStatus();
    G0 = G0Propagation.getG();

    // 2 ProbG(1)
    G1 = G;
    G1[i][j] = '1';
    lineSolving G1Propagation(G1, D);
    G1Propagation.propagate();
    G1Status = G1Propagation.getStatus();
    G1 = G1Propagation.getG();

    // 3
    if (G0Status == "CONFLICT" && G1Status == "CONFLICT")
    {
        return "CONFLICT";
    }

    array<array<char, PUZZLESIZE>, PUZZLESIZE> _G;

    // 4
    if (G0Status == "CONFLICT")
    {
        // 5
        _G = G1;
    }
    else if (G1Status == "CONFLICT")
    { // 6
        // 7
        _G = G0;
    }
    else
    {
        for (int i = 0; i < PUZZLESIZE; i++)
        {
            for (int j = 0; j < PUZZLESIZE; j++)
            {
                if (G0[i][j] == G1[i][j])
                {
                    _G[i][j] = G1[i][j];
                }
                else
                {
                    _G[i][j] = 'u';
                }
            }
        }
    }

    bool update = false;
    for (int i = 0; i < PUZZLESIZE; i++)
    {
        for (int j = 0; j < PUZZLESIZE; j++)
        {
            if (G[i][j] != _G[i][j])
            {
                update = true;
                break;
            }
        }
    }

    if (update)
    {
        G = _G;
        return "PAINTED";
    }
    return "INCOMPLETE";
}


void fp::setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G)
{
    this->G = G;
}

array<array<char, PUZZLESIZE>, PUZZLESIZE> fp::getG()
{
    return G;
}

string fp::getStatus()
{
    return status;
}
