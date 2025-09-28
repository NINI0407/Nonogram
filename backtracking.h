#ifndef BACKTRACKING_H
#define BACKTRACKING_H
#include <array>
#include <vector>
#include <iostream>
#include <string>
#include <queue>
#define PUZZLESIZE 25
using namespace std;

class backtracking
{
public:
    backtracking(array<array<char, PUZZLESIZE>, PUZZLESIZE> G, array<vector<int>, DESCRIPTIONSIZE> D);
    string backTracking(array<array<char, PUZZLESIZE>, PUZZLESIZE> _G);
    array<int, 2> choosePixel(array<array<char, PUZZLESIZE>, PUZZLESIZE> G);

    void setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G);
    array<array<char, PUZZLESIZE>, PUZZLESIZE> getG();

    string getStatus();

private:
    array<array<char, PUZZLESIZE>, PUZZLESIZE> G;
    array<vector<int>, DESCRIPTIONSIZE> D;
    string status;
};
#endif