#include <stdio.h>
#include <string>
#include <stdlib.h>
#include <stdbool.h>
#include <iostream>
#include <vector>
#include <array>
#include <map>
#include <string>
#include <queue>
#include "lineSolving.h"
#include "Puzzle.h"
#include "readD.h"

#define PUZZLESIZE 25
#define DESCRIPTIONSIZE1 50
using namespace std;

lineSolving::lineSolving(array<array<char, PUZZLESIZE>, PUZZLESIZE> _G, array<vector<int>, DESCRIPTIONSIZE> D)
{
    // printf("LineS\n");
    // for(int w=0; w<PUZZLESIZE; w++){
    //         for(int s=0; s<PUZZLESIZE; s++){
    //             printf("%c ", G[w][s]);
    //         }
    //         printf("\n");
    //     }
    G = _G;
    this->D = D;
}

bool lineSolving::fix(int i, int j) // i代表第幾個格子，j代表第幾個提示
{
    // printf("fix %d %d\n", i, j);

    if (i < -1)
    {
        return false;
    }
    else if ((i == 0 || i == -1) && j == -1)
    {
        return true;
    }
    else if ((i == 0 || i == -1) && j >= 0)
    {
        return false;
    }
    else
    {
        return (fix0(i, j) || fix1(i, j));
    }
}

bool lineSolving::fix0(int i, int j)
{
    // printf("fix0 %d %d\n", i, j);
    if (s[i] != '1')
    {
        return fix(i - 1, j);
    }

    return false;
}

bool lineSolving::fix1(int i, int j)
{
    // printf("fix1 %d %d\n", i, j);
    int dj = d[j];
    if (j >= 0 && i >= dj)
    {
        for (int k = i; k > i - dj; k--)
        {
            if (s[k] == '0')
            {
                return false;
            }
        }
        if (s[i - dj] != '1')
        {
            return fix(i - dj - 1, j - 1);
        }
    }
    return false;
}

string lineSolving::paint(int i, int j)
{
    // printf("paint %d %d\n", i, j);
    if (i >= 0)
    {
        return _paint(i, j);
    }
    return "";
}

string lineSolving::_paint(int i, int j)
{
    // printf("_paint %d %d\n", i, j);

    bool f0 = fix0(i, j), f1 = fix1(i, j);

    if (f0 == true && f1 == false)
    {
        return paint0(i, j);
    }
    else if (f0 == false && f1 == true)
    {
        return paint1(i, j);
    }
    else
    {
        return merge(paint0(i, j), paint1(i, j));
    }
}

string lineSolving::paint0(int i, int j)
{
    // printf("paint0 %d %d\n", i, j);
    return paint(i - 1, j) + "0";
}

string lineSolving::paint1(int i, int j)
{
    // printf("paint1 %d %d\n", i, j);
    string tmp = "0";
    int dj = this->d[j];
    for (int k = 1; k <= dj; k++)
    {
        tmp = tmp + "1";
    }
    return paint(i - dj - 1, j - 1) + tmp;
}

string lineSolving::merge(string s0, string s1)
{
    // printf("merge\n");
    string tmp = "";
    for (int i = 0; i < s0.length(); i++)
    {
        if (s0[i] == '0' && s1[i] == '0')
        {
            tmp += "0";
        }
        else if (s0[i] == '1' && s1[i] == '1')
        {
            tmp += "1";
        }
        else
        {
            tmp += "u";
        }
    }
    return tmp;
}

void lineSolving::propagate()
{
    map<int, array<char, PUZZLESIZE + 1>> L;
    queue<int> q;

    // 2
    for (int i = 0; i < PUZZLESIZE; i++)
    {
        array<char, PUZZLESIZE + 1> tmp;
        tmp[0] = '0';
        for (int j = 0; j < PUZZLESIZE; j++)
        { // col 0-24
            tmp[j + 1] = G[j][i];
        }
        L[i] = tmp;
        q.push(i);

        tmp[0] = '0';
        for (int j = 0; j < PUZZLESIZE; j++)
        { // row 25-49
            tmp[j + 1] = G[i][j];
        }
        L[i + PUZZLESIZE] = tmp;
        q.push(i + PUZZLESIZE);
    }

    // 3
    while (!q.empty())
    {

        // 4
        int lnum = q.front();
        q.pop();
        this->s = L[lnum];
        this->d = this->D[lnum];

        // printf("%d: ", lnum);
        // for (int i = 0; i < PUZZLESIZE+1; i++)
        // {
        //     printf("%c ", s[i]);
        // }
        // printf("\nd:");
        // for(int i=0; i<d.size(); i++){
        //     printf("%d ", d[i]);
        // }
        // printf("\n");

        // 6
        if (fix(PUZZLESIZE, d.size() - 1) == false)
        {
            status = "CONFLICT";
            return;
        }

        string s_new = paint(PUZZLESIZE, d.size() - 1);

        // printf("%d: ", lnum);
        // for (int i = 0; i < s_new.length(); i++)
        // {
        //     printf("%c ", s_new[i]);
        // }
        // printf("\n");
        // s_new = s_new.substr(1);

        string strl;
        for (int i = 0; i < PUZZLESIZE + 1; i++)
        {
            strl += L[lnum][i];
        }

        if (strl != s_new)
        {
            for (int j = 1; j < PUZZLESIZE + 1; j++)
            {
                if (s[j] != s_new[j])
                {

                    // 8
                    if (lnum < PUZZLESIZE) // col
                    {
                        G[j - 1][lnum] = s_new[j];

                        array<char, PUZZLESIZE + 1> tmp;
                        tmp[0] = '0';
                        for (int i = 0; i < PUZZLESIZE; i++)
                        {
                            tmp[i + 1] = G[j - 1][i]; // correspond row
                        }

                        L.erase(j + PUZZLESIZE - 1);
                        L[j + PUZZLESIZE - 1] = tmp;

                        // 9
                        if (!isInQueue(q, j + PUZZLESIZE - 1))
                        {
                            q.push(j + PUZZLESIZE - 1); // put row to q
                        }
                    }
                    else // row
                    {
                        G[lnum - PUZZLESIZE][j - 1] = s_new[j];

                        array<char, PUZZLESIZE + 1> tmp;
                        tmp[0] = '0';
                        for (int i = 0; i < PUZZLESIZE; i++)
                        {
                            tmp[i + 1] = G[i][j - 1]; // correspond col
                        }

                        L.erase(j - 1);
                        L[j - 1] = tmp;

                        if (!isInQueue(q, j - 1))
                        {
                            q.push(j - 1); // put col to q
                        }
                    }
                }
            }
        }
    }

    // 12 13
    for (int i = 0; i < PUZZLESIZE; i++)
    {
        for (int j = 0; j < PUZZLESIZE; j++)
        {
            if (G[i][j] == 'u')
            {
                status = "INCOMPLETE";
                return;
            }
        }
    }
    status = "SOLVED";
    return;
}

template <typename T>
bool lineSolving::isInQueue(std::queue<T> q, const T &value)
{
    // 遍历整个队列
    while (!q.empty())
    {
        if (q.front() == value)
        {
            return true; // 找到目标元素
        }
        q.pop();
    }
    return false; // 未找到目标元素
}

void lineSolving::setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G)
{
    this->G = G;
}
array<array<char, PUZZLESIZE>, PUZZLESIZE> lineSolving::getG()
{
    return G;
}

string lineSolving::getStatus()
{
    return status;
}