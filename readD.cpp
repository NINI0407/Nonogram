#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <array>
#include <vector>
#include "readD.h"
#define DESCRIPTIONSIZE 50
using namespace std;

array<vector<int>, DESCRIPTIONSIZE> readD::getData(int t)
{
    std::ifstream file("input.txt");
    if (!file.is_open())
    {
        cerr << "cannot open file" << endl;
        return {};
    }

    string line;

    // 跳過指定行數
    for (int k = 0; k < t * 51; k++)
    {
        getline(file, line);
    }

    getline(file, line); // skip first line
    array<vector<int>, DESCRIPTIONSIZE> D;

    int i = 0;
    while (getline(file, line) && i < DESCRIPTIONSIZE)
    {
        istringstream stream(line);
        string token;
        int value;

        while (getline(stream, token, '\t'))
        {
            D[i].push_back(stoi(token)); // 使用 stoi 將字串轉換為整數
        }

        i++;
    }

    file.close();
    return D;
}
