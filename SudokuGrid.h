//
//  SudokuGrid.h
//  hello_qt
//
//  Created by Samuel Eriksson on 2025-08-24.
//

#pragma once
#include <array>
#include <string>

class SudokuGrid {
public:
    static constexpr int N   = 9;  // board size
    static constexpr int BOX = 3;  // subgrid size
    SudokuGrid();
    void setValueAt(int x, int y, int value);
    int getValueAt(int x, int y) const;
    std::array<std::array<int,N>,N>& getGrid();
    const std::array<std::array<int,N>,N>& getGrid() const;
    void print() const;
    bool validSolution() const;
    bool solve();
    
private:
    std::array<int, N> rowMask{};
    std::array<int, N> colMask{};
    std::array<int, N> boxMask{};
    std::array<std::array<int,N>,N> grid{};
    int boxIndex(int x, int y) const;
    bool solveRecursive();
    bool valueInArea(int x, int y, int value) const;
    bool valueInRow(int x, int y, int value) const;
    bool valueInCol(int x, int y, int value) const;
    bool validValue(int x, int y, int value) const;
    int findBestCell(int& bestX, int& bestY) const;
    int countOptions(int x ,int y) const;
};
