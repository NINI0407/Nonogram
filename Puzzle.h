#ifndef PUZZLE_H
#define PUZZLE_H
#include <iostream>
#include <array>
#include <string>
#include <vector>
#define PUZZLESIZE 25
#define DESCRIPTIONSIZE 50
using namespace std;

class Puzzle{
    public:
        Puzzle();
        array<array<char, PUZZLESIZE>, PUZZLESIZE> getG();
        void setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G);

        array<vector<int>, DESCRIPTIONSIZE> getD();

        string getStatus();
        void setStatus(string status);

        vector<array<int, 2>> getPiAll();
        void setPiAll(vector<array<int, 2>> pi_All);
    private:
        array<array<char, PUZZLESIZE>, PUZZLESIZE> G;
        array<vector<int>, DESCRIPTIONSIZE> D;
        string statusG;
        vector<array<int, 2>> pi_all;
        
};

#endif