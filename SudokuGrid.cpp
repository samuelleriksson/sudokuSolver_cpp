//
//  SudokuGrid.cpp
//  hello_qt
//
//  Created by Samuel Eriksson on 2025-08-24.
//

#include "SudokuGrid.h"
#include <iostream>

#include <bitset>

SudokuGrid::SudokuGrid() {
    for(int x=0;x<N;x++) {
        for(int y=0;y<N;y++) {
            grid[x][y] = 0;
        }
    }
    rowMask.fill(0);
    colMask.fill(0);
    boxMask.fill(0);
}

void SudokuGrid::print() const {

    for(int y=N-1;y>=0;y--) {
        for(int x=0;x<N;x++) {
            std::cout << " " <<grid[x][y] << " ";
            if((x+1)%BOX==0) std::cout << "  ";
        }
        std::cout << "\n";
        if(y%BOX==0) std::cout << "\n";
    }

}
bool SudokuGrid::valueInArea(int x, int y, int value) const{
    int lowBound_x = (x/BOX)*BOX;
    int upperBound_x = lowBound_x+BOX;
    int lowBound_y = (y/BOX)*BOX;
    int upperBound_y = lowBound_y+BOX;

    for(int i = lowBound_x; i<upperBound_x; i++) {
        for(int j = lowBound_y; j<upperBound_y; j++) {
            if(x!=i || y!=j)
            {
                if(grid[i][j] == value) return true;
            }
                
        }
    }
    return false;
}
bool SudokuGrid::valueInRow(int x, int y, int value) const{
    for(int i=0;i<N;i++) {
        if(i!=x)
            if(grid[i][y] == value) return true;
    }
    return false;
}
bool SudokuGrid::valueInCol(int x, int y, int value) const{
    for(int i=0;i<N;i++) {
        if(i!=y)
            if(grid[x][i] == value) return true;
    }
    return false;
}

bool SudokuGrid::validValue(int x, int y, int value) const{
    
    int bit = 1<<value;
    int b = boxIndex(x, y);
    
    return !(boxMask[b]&bit)&&!(rowMask[y]&bit)&&!(colMask[x]&bit);
}
bool SudokuGrid::validSolution() const{
    for(int x=0;x<N;x++) {
        for(int y=0;y<N;y++) {
            if(grid[x][y]!=0)
                if(valueInCol(x, y, grid[x][y])||valueInRow(x, y, grid[x][y])||valueInArea(x, y, grid[x][y])){
                    return false;
                }
        }
    }
    return true;
}
bool SudokuGrid::solve() {
    if(!validSolution()) return false;  //Check if input from user is a feasible combo before rekursion
    return solveRecursive();
}

bool SudokuGrid::solveRecursive() {
    int x,y;
    int k = findBestCell(x, y);
    
    if(k==-1) return true;                      //No empty cell left >> solved
    if(k==0) return false;                      //A cell with 0 options >> not solveable
    
                                               
    for(int i = 1; i <= N; i++) {               //Since validSolution is made only the non-inputs has to be checked
        if(validValue(x, y, i)) {               //If value is OK, explore next cell
            setValueAt(x, y, i);
            if(solveRecursive()) return true;
            setValueAt(x, y, 0);                            //No OK value is found. The cell is reset to 0
        }
    }
    return false;
}

int SudokuGrid::findBestCell(int& bestX, int& bestY) const {
    int minOptions = N+1;
    for(int x = 0;x<N;x++) {
        for(int y=0;y<N;y++) {
            if(grid[x][y]==0) {
                
                int options = 0;
                for(int i=1;i<=N;i++) {
                
                    if(validValue(x, y, i)) options ++;
                    if(options>=minOptions) break;
                    
                }

                if(options == 0) {
                    bestX = x; bestY = y;
                    return 0;
                }
                if(options < minOptions){
                    minOptions = options;
                    bestX = x; bestY = y;
                    if(minOptions == 1)
                        return 1;
                }
                
            }
        }
    }
    return (minOptions == N+1) ? -1 : minOptions;
}

int SudokuGrid::boxIndex(int x, int y) const {
    return (y / BOX) * BOX + (x / BOX);
}




void SudokuGrid::setValueAt(int x, int y, int value){
    int b = boxIndex(x, y);
    
    int old = grid[x][y];
    
    if(old != 0) {
        boxMask[b] &= ~(1<<old);
        rowMask[y] &= ~(1<<old);
        colMask[x] &= ~(1<<old);
    }
    
    grid[x][y]=value;
    
    if(value != 0) {
        boxMask[b] |= (1<<value);
        rowMask[y] |= (1<<value);
        colMask[x] |= (1<<value);
    }
    
}
int SudokuGrid::getValueAt(int x, int y) const {return grid[x][y];}
std::array<std::array<int,SudokuGrid::N>,SudokuGrid::N>& SudokuGrid::getGrid(){return grid;}
const std::array<std::array<int,SudokuGrid::N>,SudokuGrid::N>& SudokuGrid::getGrid() const{return grid;}


