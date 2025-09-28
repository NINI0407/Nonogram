#ifndef WRITEG_H
#define WRITEG_H
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#define PUZZLESIZE 25
using namespace std;

class writeG
{
public:
    void setData(int question, array<array<char, PUZZLESIZE>, PUZZLESIZE> G, double time);
};

#endif