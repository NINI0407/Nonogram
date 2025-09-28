#ifndef LINESLOVING_H
#define LINESLOVING_H
#include <array>
#include <vector>
#include <iostream>
#include <string>
#include <queue>
#include "Puzzle.h"
#define PUZZLESIZE 25
using namespace std;

class lineSolving
{
public:
    lineSolving(array<array<char, PUZZLESIZE>, PUZZLESIZE> _G, array<vector<int>, DESCRIPTIONSIZE> D);

    bool fix(int i, int j);
    bool fix0(int i, int j);
    bool fix1(int i, int j);

    string paint(int i, int j);
    string _paint(int i, int j);
    string paint0(int i, int j);
    string paint1(int i, int j);

    string merge(string s0, string s1);

    void propagate();

    template <typename T>
    bool isInQueue(std::queue<T> q, const T &value);

    void setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G);
    array<array<char, PUZZLESIZE>, PUZZLESIZE> getG();

    string getStatus();

private:
    vector<int> d;
    string status;
    array<char, PUZZLESIZE + 1> s;
    array<vector<int>, DESCRIPTIONSIZE> D;
    array<array<char, PUZZLESIZE>, PUZZLESIZE> G;
};
#endif