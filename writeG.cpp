#include <iostream>
#include <fstream>
#include <string>
#include "writeG.h"
#define PUZZLESIZE 25
using namespace std;

void writeG::setData(int question, array<array<char, PUZZLESIZE>, PUZZLESIZE> G, double time)
{
    string filename = "ans.txt";
    ofstream outfile;

    outfile.open(filename, ios::app); // ios::app 表示附加模式
    // 確認檔案是否成功開啟
    if (outfile.is_open())
    {
        // 寫入 array 到檔案
        outfile << "$" << question << "\n";
        for (int i = 0; i < PUZZLESIZE; i++)
        {
            for (int j = 0; j < PUZZLESIZE; j++)
            {
                outfile << G[i][j] << " "; // 以空格分隔每個元素
            }
            outfile << endl; // 換行
        }
        outfile << "TIME: " << time << " sec\n";
        outfile.close();
    }
    else{
        cerr << "Error: Unable to open file." << std::endl;
    }

}