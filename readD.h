#ifndef READD_H
#define READD_H
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#define DESCRIPTIONSIZE 50
using namespace std;

class readD{
    public:
        array<vector<int>, DESCRIPTIONSIZE> getData(int t);
};

#endif