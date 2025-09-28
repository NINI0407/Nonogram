#include <string>
#include <stdbool.h>
#include <iostream>
#include <sstream>
#include <vector>
#include <array>
#include "Puzzle.h"
#include "readD.h"
#define PUZZLESIZE 25
#define DESCRIPTIONSIZE 50
using namespace std;

Puzzle::Puzzle(){
        readD read;
        //initialize
        for(int i=0; i<PUZZLESIZE; i++){
            for(int j=0; j<PUZZLESIZE; j++){
                G[i][j] = 'u'; 
            }
        }

        //read file
        D = read.getData();
}

array<array<char, PUZZLESIZE>, PUZZLESIZE> Puzzle::getG(){
    return G;
}

void Puzzle::setG(array<array<char, PUZZLESIZE>, PUZZLESIZE> G){
    // for(int i=0; i<PUZZLESIZE; i++){
    //     for(int j=0; j<PUZZLESIZE; j++){
    //         this -> G[i][j] = G[i][j];
    //     }
    // }
    this -> G = G;
}

array<vector<int>, DESCRIPTIONSIZE> Puzzle::getD(){
    return D;
}

string Puzzle::getStatus(){
    return statusG;
}

void Puzzle::setStatus(string status){
    statusG = status;
}

vector<array<int, 2>> Puzzle::getPiAll(){
    return pi_all;
}
void Puzzle::setPiAll(vector<array<int, 2>> pi_All){
    pi_all = pi_All;
}