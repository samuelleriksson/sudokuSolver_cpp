#include "SudokuGrid.h"
#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
    SudokuGrid grid;
    grid.setValueAt(0, 8, 1);
    grid.setValueAt(1, 8, 2);
    grid.setValueAt(2, 8, 3);
    grid.setValueAt(0, 7, 4);
    grid.setValueAt(1, 7, 5);
    grid.setValueAt(2, 7, 6);
    
    //grid.setValueAt(3, 6, 7);

    grid.print();
    grid.solve();
    grid.print();

    std::cout << grid.solve() << std::endl;

    std::cout << grid.validSolution() << std::endl;
}

