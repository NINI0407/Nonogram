#ifndef FP_H
#define FP_H
#include <array>
#include <iostream>
#include <string>
#include "Puzzle.h"
#include "lineSolving.h"
#define PUZZLESIZE 25
using namespace std;

class fp{
    public:
        fp(array<array<char, PUZZLESIZE>, PUZZLESIZE> _G, array<vector<int>, DESCRIPTIONSIZE> D);

        void fp1();

        string probe(int i, int j);
        string probeG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G);

        void setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G);
        array<array<char, PUZZLESIZE>, PUZZLESIZE> getG();

        string getStatus();

    private:
        int newP01 = 0;
        string status;
        array<array<char, PUZZLESIZE>, PUZZLESIZE> G;
        array<array<char, PUZZLESIZE>, PUZZLESIZE> G0;
        array<array<char, PUZZLESIZE>, PUZZLESIZE> G1;
        array<vector<int>, DESCRIPTIONSIZE> D;
};

#endif